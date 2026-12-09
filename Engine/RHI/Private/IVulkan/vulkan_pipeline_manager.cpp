#include "IVulkan/vulkan_pipeline_manager.hpp"
#include "IVulkan/vulkan_device.hpp"
#include "IVulkan/vulkan_pipeline.hpp"
#include "IVulkan/vulkan_physical_device.hpp"
#include "volk.h"
#include <cassert>
#include <cstring>
#include <optional>
#include <vector>

namespace RHI
{
    namespace
    {
       

        struct CacheHeader
        {
            uint32_t magic = 0x50424B43;    // 'PBKC'
            uint32_t version = 1;
            uint32_t driverVersion = 0;
            uint32_t vendorID = 0;
            uint32_t deviceID = 0;
            uint8_t  pipelineCacheUUID[VK_UUID_SIZE]{};
            uint32_t binaryCount = 0;
        };

        
        CacheHeader MakeCacheHeader(VulkanDevice& vulkanDevice)
        {
            
            VkPhysicalDeviceProperties props = vulkanDevice.GetPhysicalDevice()->API_VULKAN().GetLimits();

            CacheHeader header;
            header.driverVersion = props.driverVersion;
            header.vendorID = props.vendorID;
            header.deviceID = props.deviceID;
            std::memcpy(header.pipelineCacheUUID, props.pipelineCacheUUID, VK_UUID_SIZE);
            return header;
        }

        bool IsCompatible(const CacheHeader& a, const CacheHeader& b)
        {
            return a.magic == b.magic && a.version == b.version
                && a.driverVersion == b.driverVersion
                && a.vendorID == b.vendorID && a.deviceID == b.deviceID
                && std::memcmp(a.pipelineCacheUUID, b.pipelineCacheUUID, VK_UUID_SIZE) == 0;
        }

        
        void AppendRaw(Bytes& out, const void* data, size_t size)
        {
            auto bytes = static_cast<const uint8_t*>(data);
            out.insert(out.end(), bytes, bytes + size);
        }

        template<typename T>
        void Append(Bytes& out, const T& value)
        {
            AppendRaw(out, &value, sizeof(T));
        }

        struct Reader
        {
            const Bytes& bytes;
            size_t pos = 0;

            size_t Remaining() const { return bytes.size() - pos; }
            void   Skip(size_t count) { pos += count; }

            
            void* Current() const { return const_cast<uint8_t*>(bytes.data()) + pos; }

            bool Read(void* dst, size_t size)
            {
                if (size > Remaining()) return false;
                std::memcpy(dst, bytes.data() + pos, size);
                pos += size;
                return true;
            }

            template<typename T>
            bool Read(T& value) { return Read(&value, sizeof(T)); }
        };

        
        void WriteBinary(Bytes& out, const VkPipelineBinaryKeyKHR& key, const std::vector<uint8_t>& data)
        {
            Append(out, key.keySize);
            AppendRaw(out, key.key, key.keySize);
            Append(out, (uint64_t)data.size());
            AppendRaw(out, data.data(), data.size());
        }

        
        bool ReadBinary(Reader& reader, VkPipelineBinaryKeyKHR& key, VkPipelineBinaryDataKHR& data)
        {
            key = { VK_STRUCTURE_TYPE_PIPELINE_BINARY_KEY_KHR };
            uint64_t dataSize = 0;

            if (!reader.Read(key.keySize) || key.keySize > VK_MAX_PIPELINE_BINARY_KEY_SIZE_KHR)
                return false;
            if (!reader.Read(key.key, key.keySize))
                return false;
            if (!reader.Read(dataSize) || dataSize > reader.Remaining())
                return false;

            data = { (size_t)dataSize, reader.Current() };
            reader.Skip((size_t)dataSize);
            return true;
        }

        
        void DestroyBinaries(VkDevice device, std::vector<VkPipelineBinaryKHR>& binaries)
        {
            for (VkPipelineBinaryKHR binary : binaries)
                if (binary != VK_NULL_HANDLE)
                    vkDestroyPipelineBinaryKHR(device, binary, nullptr);
            binaries.clear();
        }

        struct ParsedCache
        {
            std::vector<VkPipelineBinaryKeyKHR>  keys;
            std::vector<VkPipelineBinaryDataKHR> datas;
        };

        bool ParseCache(const Bytes& cache, const CacheHeader& expected, ParsedCache& out)
        {
            Reader reader{ cache };

            CacheHeader header;
            if (!reader.Read(header) || !IsCompatible(header, expected) || header.binaryCount == 0)
                return false;

            out.keys.resize(header.binaryCount);
            out.datas.resize(header.binaryCount);
            for (uint32_t i = 0; i < header.binaryCount; ++i)
                if (!ReadBinary(reader, out.keys[i], out.datas[i]))
                    return false;

            return true;
        }

        
        bool CreateBinariesFromCache(VkDevice device, const CacheHeader& expected,
            const Bytes& cache, std::vector<VkPipelineBinaryKHR>& outBinaries)
        {
            ParsedCache parsed;
            if (!ParseCache(cache, expected, parsed))
                return false;

            const uint32_t count = (uint32_t)parsed.keys.size();

            VkPipelineBinaryKeysAndDataKHR keysAndData{ count, parsed.keys.data(), parsed.datas.data() };
            VkPipelineBinaryCreateInfoKHR createInfo{ VK_STRUCTURE_TYPE_PIPELINE_BINARY_CREATE_INFO_KHR };
            createInfo.pKeysAndDataInfo = &keysAndData;

            outBinaries.assign(count, VK_NULL_HANDLE);
            VkPipelineBinaryHandlesInfoKHR handles{ VK_STRUCTURE_TYPE_PIPELINE_BINARY_HANDLES_INFO_KHR };
            handles.pipelineBinaryCount = count;
            handles.pPipelineBinaries = outBinaries.data();

            if (vkCreatePipelineBinariesKHR(device, &createInfo, nullptr, &handles) != VK_SUCCESS)
            {
                DestroyBinaries(device, outBinaries);
                return false;
            }
            return true;
        }

        
        std::vector<VkPipelineBinaryKHR> ExtractBinaries(VkDevice device, VkPipeline pipeline)
        {
            VkPipelineBinaryCreateInfoKHR createInfo{ VK_STRUCTURE_TYPE_PIPELINE_BINARY_CREATE_INFO_KHR };
            createInfo.pipeline = pipeline;
            VkPipelineBinaryHandlesInfoKHR handles{ VK_STRUCTURE_TYPE_PIPELINE_BINARY_HANDLES_INFO_KHR };

            
            if (vkCreatePipelineBinariesKHR(device, &createInfo, nullptr, &handles) != VK_SUCCESS
                || handles.pipelineBinaryCount == 0)
                return {};

            
            std::vector<VkPipelineBinaryKHR> binaries(handles.pipelineBinaryCount, VK_NULL_HANDLE);
            handles.pPipelineBinaries = binaries.data();

            if (vkCreatePipelineBinariesKHR(device, &createInfo, nullptr, &handles) != VK_SUCCESS)
            {
                DestroyBinaries(device, binaries);
                return {};
            }
            return binaries;
        }

        bool ReadBinaryData(VkDevice device, VkPipelineBinaryKHR binary,
            VkPipelineBinaryKeyKHR& outKey, std::vector<uint8_t>& outData)
        {
            VkPipelineBinaryDataInfoKHR info{ VK_STRUCTURE_TYPE_PIPELINE_BINARY_DATA_INFO_KHR };
            info.pipelineBinary = binary;
            outKey = { VK_STRUCTURE_TYPE_PIPELINE_BINARY_KEY_KHR };

            size_t size = 0;
            if (vkGetPipelineBinaryDataKHR(device, &info, &outKey, &size, nullptr) != VK_SUCCESS)
                return false;

            outData.resize(size);
            return vkGetPipelineBinaryDataKHR(device, &info, &outKey, &size, outData.data()) == VK_SUCCESS;
        }

        bool SerializeBinaries(VkDevice device, const CacheHeader& header,
            const std::vector<VkPipelineBinaryKHR>& binaries, Bytes& out)
        {
            CacheHeader fileHeader = header;
            fileHeader.binaryCount = (uint32_t)binaries.size();
            Append(out, fileHeader);

            for (VkPipelineBinaryKHR binary : binaries)
            {
                VkPipelineBinaryKeyKHR key;
                std::vector<uint8_t>   data;
                if (!ReadBinaryData(device, binary, key, data))
                    return false;
                WriteBinary(out, key, data);
            }
            return true;
        }

        void ReleaseCapturedData(VkDevice device, VkPipeline pipeline)
        {
            VkReleaseCapturedPipelineDataInfoKHR info{ VK_STRUCTURE_TYPE_RELEASE_CAPTURED_PIPELINE_DATA_INFO_KHR };
            info.pipeline = pipeline;
            vkReleaseCapturedPipelineDataKHR(device, &info, nullptr);
        }

        std::optional<Bytes> CaptureAndSerialize(VkDevice device, const CacheHeader& header, VkPipeline pipeline)
        {
            std::vector<VkPipelineBinaryKHR> binaries = ExtractBinaries(device, pipeline);

            Bytes serialized;
            const bool success = !binaries.empty() && SerializeBinaries(device, header, binaries, serialized);

            DestroyBinaries(device, binaries);
            ReleaseCapturedData(device, pipeline);

            if (!success)
                return std::nullopt;
            return serialized;
        }

        
        struct BatchEntry
        {
            BatchEntry() = default;
            BatchEntry(const BatchEntry&) = delete;

            VkGraphicsPipelineCreateInfo     createInfo{};
            VkPipelineBinaryInfoKHR          binaryInfo{ VK_STRUCTURE_TYPE_PIPELINE_BINARY_INFO_KHR };
            VkPipelineCreateFlags2CreateInfo captureFlags{ VK_STRUCTURE_TYPE_PIPELINE_CREATE_FLAGS_2_CREATE_INFO };
            std::vector<VkPipelineBinaryKHR> binaries;
            bool       usesCache = false;
            VkPipeline handle = VK_NULL_HANDLE;
        };

        template<typename T>
        T* FindInChain(const void* pNext, VkStructureType type)
        {
            for (auto* s = static_cast<const VkBaseInStructure*>(pNext); s; s = s->pNext)
                if (s->sType == type)
                    return const_cast<T*>(reinterpret_cast<const T*>(s));
            return nullptr;
        }

        void ChainCachedBinaries(BatchEntry& entry)
        {
            entry.binaryInfo.binaryCount = (uint32_t)entry.binaries.size();
            entry.binaryInfo.pPipelineBinaries = entry.binaries.data();
            entry.binaryInfo.pNext = entry.createInfo.pNext;
            entry.createInfo.pNext = &entry.binaryInfo;
            entry.usesCache = true;
        }

       
        void ChainCaptureRequest(BatchEntry& entry)
        {
            
            if (auto* existing = FindInChain<VkPipelineCreateFlags2CreateInfo>(
                entry.createInfo.pNext, VK_STRUCTURE_TYPE_PIPELINE_CREATE_FLAGS_2_CREATE_INFO))
            {
                existing->flags |= VK_PIPELINE_CREATE_2_CAPTURE_DATA_BIT_KHR;
                return;
            }

            entry.captureFlags.flags = VK_PIPELINE_CREATE_2_CAPTURE_DATA_BIT_KHR;
            entry.captureFlags.pNext = entry.createInfo.pNext;
            entry.createInfo.pNext = &entry.captureFlags;
        }

        void PrepareEntry(VkDevice device, const CacheHeader& expected, const VulkanPipelineBuilder& builder,
            const std::optional<Bytes>& cache, BatchEntry& entry)
        {
            entry.createInfo = builder.GetGraphicsPipelineInfo();

            if (cache && CreateBinariesFromCache(device, expected, *cache, entry.binaries))
                ChainCachedBinaries(entry);
            else
                ChainCaptureRequest(entry);
        }

       
        void CreatePipelines(VkDevice device, std::vector<BatchEntry>& entries)
        {
            std::vector<VkGraphicsPipelineCreateInfo> createInfos;
            createInfos.reserve(entries.size());
            for (const BatchEntry& entry : entries)
                createInfos.push_back(entry.createInfo);

            std::vector<VkPipeline> handles(entries.size(), VK_NULL_HANDLE);
            vkCreateGraphicsPipelines(device, VK_NULL_HANDLE, (uint32_t)createInfos.size(),
                createInfos.data(), nullptr, handles.data());

            
            for (size_t i = 0; i < entries.size(); ++i)
                entries[i].handle = handles[i];
        }
    }

    
    VulkanPipelineManager::VulkanPreparedPipeline::VulkanPreparedPipeline(
        VulkanDevice& vulkanDevice, const GraphicsPipelineCreateInfo& graphicsPipelineCreateInfo)
        : vulkanPipelineBuilder(vulkanDevice, graphicsPipelineCreateInfo)
    {
        pipelineKey.Data = vulkanPipelineBuilder.GetPipelineKey();
    }

    std::unique_ptr<PipelineManager::PreparedPipeline> VulkanPipelineManager::GetPreparedPipeline(
        const GraphicsPipelineCreateInfo& graphicsPipelineCreateInfo)
    {
        return std::make_unique<VulkanPreparedPipeline>(device->API_VULKAN(), graphicsPipelineCreateInfo);
    }

   
    std::vector<VulkanPipelineManager::VulkanPreparedPipeline*>
        VulkanPipelineManager::GetVulkanPreparedPipelinesFromPipelineRequest(
            const std::vector<PipelineRequest>& pipelineRequests)
    {
        std::vector<VulkanPreparedPipeline*> prepared;
        prepared.reserve(pipelineRequests.size());

        for (const PipelineRequest& request : pipelineRequests)
        {
            VulkanPreparedPipeline* vulkanPrepared = dynamic_cast<VulkanPreparedPipeline*>(request.PreparedPipeline);
            prepared.push_back(vulkanPrepared);
        }
        return prepared;
    }

    std::vector<PipelineManager::PipelineResult> VulkanPipelineManager::RequestGraphicsPipelines(
        const std::vector<PipelineRequest>& pipelineRequests)
    {
        std::vector<PipelineResult> pipelineResults(pipelineRequests.size());
        if (pipelineRequests.empty())
            return pipelineResults;

        VulkanDevice& vulkanDevice = device->API_VULKAN();
        const VkDevice vkDevice = vulkanDevice.GetVkDevice();
        const CacheHeader header = MakeCacheHeader(vulkanDevice);

        std::vector<VulkanPreparedPipeline*> prepared = GetVulkanPreparedPipelinesFromPipelineRequest(pipelineRequests);

        
        std::vector<BatchEntry> entries(pipelineRequests.size());
        for (size_t i = 0; i < entries.size(); ++i)
            PrepareEntry(vkDevice, header, prepared[i]->vulkanPipelineBuilder,pipelineRequests[i].PipelineCache, entries[i]);

        
        CreatePipelines(vkDevice, entries);
        for (size_t i = 0; i < entries.size(); ++i)
        {
            BatchEntry& entry = entries[i];

            if (entry.usesCache)
                DestroyBinaries(vkDevice, entry.binaries);
            else if (entry.handle != VK_NULL_HANDLE)
                pipelineResults[i].CapturedCache = CaptureAndSerialize(vkDevice, header, entry.handle);

            if (entry.handle != VK_NULL_HANDLE)
            {
                std::unique_ptr<VulkanPipeline> newVulkanPipeline = std::make_unique<VulkanPipeline>(
                    device,
                    PipelineType::PT_Graphics,
                    entry.handle);

                VulkanPipeline* rawVulkanPipeline = newVulkanPipeline.get();
                pipelineResults[i].Pipeline = rawVulkanPipeline;

                
            }
        }

        return pipelineResults;
    }
}