#include "file_stream.hpp"
#include "assertion_macros.hpp"
#include <fstream>
#include <Windows.h>
#include <algorithm>
namespace FileSystem
{
	bool SyncFileToDisk(const std::filesystem::path& path)
	{
#if defined(_WIN32)
		HANDLE h = CreateFileW(path.c_str(), GENERIC_WRITE,
			FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr, OPEN_EXISTING,
			FILE_ATTRIBUTE_NORMAL, nullptr);
		if (h == INVALID_HANDLE_VALUE) return false;
		const bool flushed = FlushFileBuffers(h) != 0;
		CloseHandle(h);
		return flushed;
#else
		int fd = ::open(path.c_str(), O_RDONLY);
		if (fd < 0) return false;
		const bool ok = ::fsync(fd) == 0;
		::close(fd);
		return ok;
#endif
	}
	FileStream::FileStream(const std::filesystem::path& filePath) : filePath(filePath)
	{
		check(IsValidFile());
	}

	bool FileStream::IsValidFile() const
	{
		return std::filesystem::exists(filePath) && std::filesystem::is_regular_file(filePath);
	}

	bool FileStream::Remove()
	{
		return std::filesystem::remove(filePath);
	}

	std::filesystem::path FileStream::GetFilePath() const
	{
		return filePath;
	}

	// Reading
	ReadFileStream::ReadFileStream(const std::filesystem::path& filePath)
		: FileStream(filePath)
	{

	}

	std::optional<ReadFileStream> ReadFileStream::Create(const std::filesystem::path& filePath, bool isBinary)
	{
		ReadFileStream readFileStream(filePath);
		if (readFileStream.Open(isBinary))
		{
			return readFileStream;
		}
		else {
			return std::nullopt;
		}
	}
	bool ReadFileStream::Open(bool isBinary)
		
	{
		if (!IsValidFile())
		{
			return false;
		}

		std::ios::openmode openMode = std::ios::in;
		if (isBinary)
		{
			openMode |= std::ios::binary;
		}

		fileStream.open(filePath, openMode);
		if (!fileStream.is_open())
		{
			return false;
		}

		std::error_code ec;
		size = std::filesystem::file_size(filePath, ec);
		if (ec)
		{
			fileStream.close();
			size = 0;
		}
		return true;
	}

	bool ReadFileStream::IsOpen() const
	{
		return fileStream.is_open() && !hasFailed;
	}

	uint64_t ReadFileStream::Tell()
	{
		if (!IsOpen())
		{
			return 0;
		}

		const std::streamoff position = fileStream.tellg();
		return position < 0 ? 0 : static_cast<uint64_t>(position);
	}

	bool ReadFileStream::IsEnd()
	{
		return Tell() >= size;
	}

	bool ReadFileStream::Seek(uint64_t position)
	{
		if (!IsOpen() || position > size)
		{
			return false;
		}

		fileStream.clear();   // a previous read to the end sets eofbit, which blocks seeking
		fileStream.seekg(static_cast<std::streamoff>(position), std::ios::beg);
		if (fileStream.fail())
		{
			hasFailed = true;
			return false;
		}
		return true;
	}

	bool ReadFileStream::Skip(uint64_t byteCount)
	{
		const uint64_t current = Tell();
		if (byteCount > size - current)   // written this way to avoid overflow
		{
			return false;
		}
		return Seek(current + byteCount);
	}

	size_t ReadFileStream::Read(std::span<uint8_t> destination)
	{
		if (!IsOpen() || destination.empty())
		{
			return 0;
		}

		fileStream.read(reinterpret_cast<char*>(destination.data()),
			static_cast<std::streamsize>(destination.size()));
		const size_t bytesRead = static_cast<size_t>(fileStream.gcount());

		if (fileStream.bad())
		{
			hasFailed = true;   // real I/O error: the stream is no longer trustworthy
		}
		else
		{
			fileStream.clear(); // hitting the end of the file is normal: reset eof/fail bits
		}

		return bytesRead;
	}

	size_t ReadFileStream::Peek(std::span<uint8_t> destination)
	{
		const uint64_t startPosition = Tell();
		const size_t bytesRead = Read(destination);
		Seek(startPosition);
		return bytesRead;
	}

	std::optional<std::vector<uint8_t>> ReadFileStream::ReadAll()
	{
		if (!IsOpen())
		{
			return std::nullopt;
		}
		
		const uint64_t remaining = size - std::min<uint64_t>(Tell(), size);

		std::vector<uint8_t> data(static_cast<size_t>(remaining));
		if (Read(data) != data.size())
		{
			return std::nullopt;
		}
		return data;
	}
	// Writing
	WriteFileStream::WriteFileStream(WriteFileStream&& other) noexcept
		: FileStream(std::move(other))
		, tempFileStream(std::move(other.tempFileStream))
		, tmpPath(std::move(other.tmpPath))
		, committed(other.committed)
	{
		other.tmpPath.clear();
		other.committed = true;
	}

	WriteFileStream::WriteFileStream(const std::filesystem::path& filePath)
		: FileStream(filePath)
	{

	}
	std::optional<WriteFileStream> WriteFileStream::Create(const std::filesystem::path& filePath,bool isBinaryFormat, bool truncateContent)
	{
		WriteFileStream newWriteStream(filePath);
		if (newWriteStream.Open(isBinaryFormat, truncateContent))
		{
			return newWriteStream;
		}
		else {
			return std::nullopt;
		}
	}
	bool WriteFileStream::Open(bool isBinaryFormat, bool truncateContent)
	{
		if (!IsValidFile())
		{
			return false;
		}
		
		tmpPath = filePath;
		tmpPath += ".ntmp";
		
		if (std::filesystem::exists(tmpPath))
		{
			std::filesystem::remove(tmpPath);
		}

		std::ofstream::openmode openMode = std::ofstream::out;
		if (isBinaryFormat)
		{
			openMode |= std::ofstream::binary;
		}

		if (truncateContent)
		{
			tempFileStream.open(tmpPath,openMode);
		}
		// copy file and append writing
		else
		{
			openMode |= std::ofstream::app;
			std::error_code ec;
			if (std::filesystem::exists(filePath, ec))
			{
				std::filesystem::copy_file(filePath, tmpPath,
					std::filesystem::copy_options::overwrite_existing, ec);
				if (ec) return false;
			}
			tempFileStream.open(tmpPath, openMode);
		}
		
		return tempFileStream.is_open();
	}

	WriteFileStream::~WriteFileStream()
	{
		if (tempFileStream.is_open())
			tempFileStream.close();
		check(committed);
		if (!committed && !tmpPath.empty())
		{
			std::error_code ec;
			std::filesystem::remove(tmpPath, ec);
		}
	}

	void WriteFileStream::WriteBytes(const std::vector<uint8_t>& bytes)
	{
		if (tempFileStream.is_open())
		{
			std::lock_guard lock(writeFileMutex);
			tempFileStream.write(reinterpret_cast<const char*>(bytes.data()), bytes.size());
		}
	}
	bool WriteFileStream::Commit()
	{
		if (committed || !tempFileStream.is_open())
			return false;

		
		tempFileStream.flush();
		tempFileStream.close();
		if (tempFileStream.fail())
			return false;

		if (!SyncFileToDisk(tmpPath))
			return false;

		std::error_code ec;
		std::filesystem::rename(tmpPath, filePath, ec);
		if (ec)
			return false;

		committed = true;
		return true;
	}
}