#pragma once
#include "FileSystem.hpp"
#include "class_definition.hpp"
#include <filesystem>
#include <fstream>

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

	// creates a tmp file to make atomic saving
	// to save use Commit
	class NINO_FILESYSTEM_API WriteFileStream : public FileStream
	{
	public :
		WriteFileStream(const std::filesystem::path& filePath,bool isBinaryFormat,bool truncateContent);
		~WriteFileStream();


		void WriteBytes(const std::vector<uint8_t>& bytes);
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