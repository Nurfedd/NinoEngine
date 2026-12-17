#pragma once
#include "service.hpp"
#include "FileSystem.hpp"
#include "file_stream.hpp"
#include <filesystem>
#include <unordered_map>
#include <optional>
#include <memory>
#include <variant>

namespace FileSystem
{
	
	class NINO_FILESYSTEM_API FileService : public Core::Service
	{
		struct FileOpenedStream
		{
			NINO_MOVE_ONLY(FileOpenedStream)
		
		public :
			FileOpenedStream(WriteFileStream&& writeFileStream);
			FileOpenedStream(ReadFileStream&& readFileStream);

			std::filesystem::path GetStreamPath() const;

			WriteFileStream* GetWriteFileStream();
			ReadFileStream* GetReadFileStream();
		private :
			std::variant<WriteFileStream, ReadFileStream> openedStream;
			
		};

	public :
		~FileService();

		NINO_MOVE_ONLY(FileService);
		void AddVirtualPathDirectory(const std::filesystem::path& virtualPath, const std::filesystem::path& realPath);

		WriteFileStream* OpenWriteFileStream(const std::filesystem::path& virtualPath, bool isBinaryFormat, bool truncateContent);
		ReadFileStream* OpenReadFileStream(const std::filesystem::path& virtualPath,bool isBinary);

		bool RemoveDirectory(const std::filesystem::path& directoryVirtualPath);

		bool CloseStream(const WriteFileStream* writeStream);
		bool CloseStream(const ReadFileStream* readStream);

		bool CommitStream(WriteFileStream* writeStream);
		// Get real path from virtual
		std::optional<std::filesystem::path> ResolveVirtualPath(const std::filesystem::path& virtualPath);
	private :
		bool HasAnyStreamOpenedInAncestorDirectory(const std::filesystem::path& directoryRealPath);
		std::optional<std::filesystem::path> GetVirtualPartOfPath(const std::filesystem::path& virtualPath);
		std::filesystem::path GetSafeVirtualPath(const std::filesystem::path& virtualPath);
	private :
		
		// key is virtual, value is real path
		std::unordered_map<std::filesystem::path, std::filesystem::path> virtualPaths;
		std::unordered_map<std::filesystem::path, FileOpenedStream> openedStreams;
	};
}
