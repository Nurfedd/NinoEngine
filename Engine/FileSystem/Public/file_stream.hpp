#pragma once
#include "FileSystem.hpp"
#include "class_definition.hpp"
#include <filesystem>
#include <fstream>
#include <span>
#include <mutex>

namespace FileSystem
{
	

	
	class NINO_FILESYSTEM_API FileStream
	{
	public :
		virtual ~FileStream() = default;
		NINO_MOVE_ONLY(FileStream)
	protected :
		FileStream(const std::filesystem::path& filePath);
	public :
		bool IsValidFile() const;
		bool Remove();
		
		std::filesystem::path GetFilePath() const;
	protected :
		std::filesystem::path filePath;
	};

	class NINO_FILESYSTEM_API ReadFileStream : public FileStream
	{
	public:
		NINO_MOVE_ONLY(ReadFileStream);

		ReadFileStream(const std::filesystem::path& filePath);
		static std::optional< ReadFileStream> Create(const std::filesystem::path& filePath,bool isBinary);
		bool Open(bool isBinary);

		bool IsOpen() const;
		uint64_t Size() const { return size; }

		uint64_t Tell();

		bool IsEnd();	
		bool Seek(uint64_t position);

		bool Skip(uint64_t byteCount);
		size_t Read(std::span<uint8_t> destination);

		size_t Peek(std::span<uint8_t> destination);
		std::optional<std::vector<uint8_t>> ReadAll();

	private:
		std::ifstream fileStream;
		uint64_t size = 0;
		bool hasFailed = false;
	};

	// creates a tmp file to make atomic saving
	// to save use Commit
	class NINO_FILESYSTEM_API WriteFileStream : public FileStream
	{
	public :

		WriteFileStream(const WriteFileStream&) = delete;
		WriteFileStream& operator=(const WriteFileStream&) = delete;
		WriteFileStream(WriteFileStream&& other) noexcept;
		WriteFileStream& operator=(WriteFileStream&&) = delete;


		WriteFileStream(const std::filesystem::path& filePath);
		static std::optional<WriteFileStream> Create(const std::filesystem::path& filePath,bool isBinaryFormat, bool truncateContent);

		bool Open(bool isBinaryFormat,bool truncateContent);
		~WriteFileStream();


		void WriteBytes(const std::vector<uint8_t>& bytes);
		bool Commit();

		template<typename T>
		FileStream& operator<<(const T& value)
		{
			std::lock_guard lock(writeFileMutex);
			tempFileStream << value;
			return *this;
		}
	private :
		std::filesystem::path tmpPath;
		std::mutex writeFileMutex;
		std::ofstream tempFileStream;
		bool committed = false;
	};
}