#pragma once
#include "FileSystem.hpp"
#include "class_definition.hpp"
#include <filesystem>
#include <fstream>
#include <span>

namespace FileSystem
{
	

	
	class NINO_FILESYSTEM_API FileStream
	{
	public :
		virtual ~FileStream() = default;
		NINO_NONCOPYABLE(FileStream)
	protected :
		FileStream(const std::filesystem::path& filePath);
	public :
		bool IsValidFile() const;
		bool Remove();
		
	protected :
		std::filesystem::path filePath;
	};

	class NINO_FILESYSTEM_API ReadFileStream : public FileStream
	{
	public:
		ReadFileStream(const std::filesystem::path& filePath, bool isBinary);

		// True if the file was opened successfully and no I/O error happened since
		bool IsOpen() const;

		// Total size of the file in bytes (computed once at open time)
		uint64_t Size() const { return size; }


		uint64_t Tell();

		// True if the read position is at (or past) the end of the file
		bool IsEnd();

		// Move the read position to an absolute offset. Fails if it is past the end.
		bool Seek(uint64_t position);

		// Advance the read position by N bytes without reading. Fails if it goes past the end.
		bool Skip(uint64_t byteCount);

		// Fill the caller's buffer. Returns the number of bytes actually read,
		// which is less than destination.size() at the end of the file or on error.
		size_t Read(std::span<uint8_t> destination);

		// Same as Read but does not move the read position
		size_t Peek(std::span<uint8_t> destination);

		// Read everything from the current position to the end of the file.
		// Returns nullopt on failure.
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
		WriteFileStream(const std::filesystem::path& filePath,bool isBinaryFormat,bool truncateContent);
		~WriteFileStream();


		void WriteBytes(const std::vector<uint8_t>& bytes);
		// Only commit once
		bool Commit();

		template<typename T>
		FileStream& operator<<(const T& value)
		{
			tempFileStream << value;
			return *this;
		}
	private :
		std::filesystem::path tmpPath;
		std::ofstream tempFileStream;
		bool committed = false;
	};
}