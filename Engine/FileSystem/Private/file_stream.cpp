#include "file_stream.hpp"
#include "assertion_macros.hpp"
#include <fstream>
#include <Windows.h>
namespace FileSystem
{
	bool SyncFileToDisk(const std::filesystem::path& path)
	{
#if defined(_WIN32)
		HANDLE h = CreateFileW(path.c_str(), GENERIC_WRITE,
			FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr, OPEN_EXISTING,
			FILE_ATTRIBUTE_NORMAL, nullptr);
		if (h == INVALID_HANDLE_VALUE) return false;
		const bool ok = FlushFileBuffers(h) != 0;
		CloseHandle(h);
		return ok;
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

	// Writing

	WriteFileStream::WriteFileStream(const std::filesystem::path& filePath, bool isBinaryFormat, bool truncateContent)
		: FileStream(filePath)
	{
		if (!IsValidFile())
		{
			return;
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
				if (ec) return;
			}
			tempFileStream.open(tmpPath, openMode);
		}
		check(tempFileStream.is_open());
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