#include "file_service.hpp"
#include "assertion_macros.hpp"

namespace FileSystem
{

	FileService::FileOpenedStream::FileOpenedStream(WriteFileStream&& writeFileStream)
		: openedStream(std::move(writeFileStream))
	{
	}

	FileService::FileOpenedStream::FileOpenedStream(ReadFileStream&& readFileStream)
		: openedStream(std::move(readFileStream))
	{
	}

	std::filesystem::path FileService::FileOpenedStream::GetStreamPath() const
	{
		if (std::holds_alternative<WriteFileStream>(openedStream))
		{
			return std::get<WriteFileStream>(openedStream).GetFilePath();
		}

		if (std::holds_alternative<ReadFileStream>(openedStream))
		{
			return std::get<ReadFileStream>(openedStream).GetFilePath();
		}
		checkNoEntry();
	}

	WriteFileStream* FileService::FileOpenedStream::GetWriteFileStream()
	{
		
		if (std::holds_alternative<WriteFileStream>(openedStream))
		{
			return &std::get<WriteFileStream>(openedStream);
		}
		return nullptr;
	}

	ReadFileStream* FileService::FileOpenedStream::GetReadFileStream()
	{
		if (std::holds_alternative<ReadFileStream>(openedStream))
		{
			return &std::get<ReadFileStream>(openedStream);
		}
		return nullptr;
	}

	FileService::~FileService()
	{
		check(openedStreams.empty());
	}
	void FileService::AddVirtualPathDirectory(const std::filesystem::path& virtualPath, const std::filesystem::path& realPath)
	{
		check(!virtualPath.empty());
		check(!realPath.empty());
		
		std::filesystem::path safeVirtualPath = GetSafeVirtualPath(virtualPath);
		std::filesystem::path root = std::filesystem::absolute(realPath).lexically_normal();

		virtualPaths[safeVirtualPath] = std::move(root);
	}

	WriteFileStream* FileService::OpenWriteFileStream(const std::filesystem::path& virtualPath, bool isBinaryFormat, bool truncateContent)
	{
		std::optional<std::filesystem::path> realPath = ResolveVirtualPath(virtualPath);

		if (!realPath.has_value() || openedStreams.contains(realPath.value()))
		{
			return nullptr;
		}

		std::optional<WriteFileStream> newWriteStream = WriteFileStream::Create(realPath.value(), isBinaryFormat, truncateContent);
		if (!newWriteStream.has_value())
		{
			return nullptr;
		}

		FileOpenedStream newFileOpenStream(std::move(newWriteStream.value()));
		auto [it, inserted] = openedStreams.try_emplace(realPath.value(), std::move(newFileOpenStream));

		if (!inserted)
		{
			return nullptr;
		}

		return it->second.GetWriteFileStream();
	}

	ReadFileStream* FileService::OpenReadFileStream(const std::filesystem::path& virtualPath, bool isBinary)
	{
		std::optional<std::filesystem::path> realPath = ResolveVirtualPath(virtualPath);

		if (!realPath.has_value() || openedStreams.contains(realPath.value()))
		{
			return nullptr;
		}

		std::optional<ReadFileStream> newReadStream = ReadFileStream::Create(realPath.value(), isBinary);
		if (!newReadStream.has_value())
		{
			return nullptr;
		}

		FileOpenedStream newFileOpenStream(std::move(newReadStream.value()));
		auto [it, inserted] = openedStreams.try_emplace(realPath.value(), std::move(newFileOpenStream));
		if (!inserted)
		{
			return nullptr;
		}
		return it->second.GetReadFileStream();
	}
	bool FileService::RemoveDirectory(const std::filesystem::path& directoryVirtualPath)
	{
		check(!directoryVirtualPath.empty());
		std::optional<std::filesystem::path> realPath = ResolveVirtualPath(directoryVirtualPath);

		if (!realPath.has_value())
		{
			return false;
		}

		if (HasAnyStreamOpenedInAncestorDirectory(realPath.value()))
		{
			return false;
		}

		std::filesystem::remove_all(realPath.value());
		return true;
	}
	bool FileService::CloseStream(const WriteFileStream* writeStream)
	{
		verify(writeStream);
		std::filesystem::path filePath = writeStream->GetFilePath();
		
		return openedStreams.erase(filePath) == 0;
	}

	bool FileService::CloseStream(const ReadFileStream* readStream)
	{
		verify(readStream);
		std::filesystem::path filePath = readStream->GetFilePath();
		return openedStreams.erase(filePath) == 0;

	}

	bool FileService::CommitStream(WriteFileStream* writeStream)
	{
		verify(writeStream);
		if (!writeStream->Commit())
		{
			return false;
		}
		return CloseStream(writeStream);
	}

	std::optional<std::filesystem::path> FileService::ResolveVirtualPath(const std::filesystem::path& virtualPath)
	{
		check(!virtualPath.empty());
		
		std::optional<std::filesystem::path> virtualPathPart = GetVirtualPartOfPath(virtualPath);
		if (!virtualPathPart.has_value())
		{
			return std::nullopt;
		}
		
		std::filesystem::path realPathDirectory = virtualPaths[virtualPathPart.value()];
		return realPathDirectory / virtualPath.lexically_relative(virtualPathPart.value());
	}
	bool FileService::HasAnyStreamOpenedInAncestorDirectory(const std::filesystem::path& directoryRealPath)
	{
		for (const auto& pair : openedStreams)
		{
			auto mistMatchPair = std::mismatch(pair.first.begin(), pair.first.end(), directoryRealPath.begin(), directoryRealPath.end());
			if (mistMatchPair.second == directoryRealPath.end())
			{
				return true;
			}
		}
		return false;
	}
	std::optional<std::filesystem::path> FileService::GetVirtualPartOfPath(const std::filesystem::path& virtualPath)
	{
		check(!virtualPath.empty());
		std::filesystem::path currentPath = virtualPath;

		while (!currentPath.empty())
		{
			if (virtualPaths.contains(currentPath))
			{
				return currentPath;
			}
			currentPath = currentPath.parent_path();
		}
		return std::nullopt;
	}

	std::filesystem::path FileService::GetSafeVirtualPath(const std::filesystem::path& virtualPath)
	{
		check(!virtualPath.empty());
		std::filesystem::path safePath = virtualPath.lexically_normal();
		if (!safePath.has_filename()) safePath = safePath.parent_path();

		return safePath;
	}
}