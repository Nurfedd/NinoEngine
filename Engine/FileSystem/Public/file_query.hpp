#pragma once
#include "FileSystem.hpp"
#include <filesystem>
#include <optional>
#include <stdint.h>

namespace FileSystem
{

	class NINO_FILESYSTEM_API FileQuery
	{
	public:
		static std::optional<FileQuery> Create(const std::filesystem::path& inFilePath); // Check if it exists first
		FileQuery(const std::filesystem::path& inFilePath); // Build directly the query without checking if the file exists

		bool UpdateLastSavedTime(std::filesystem::file_time_type& lastTime);
		std::filesystem::path GetFilePath() const;
		std::string GetFileExtension() const;
		std::filesystem::file_time_type GetFileLastWriteTime() const;
	private:
		const std::filesystem::path filePath;
		const std::string extension;
		std::filesystem::file_time_type lastWriteTime;
	};


	class NINO_FILESYSTEM_API DirectoryQuery
	{
	public :
		static std::optional<DirectoryQuery> Create(const std::filesystem::path& inDirectoryPath,uint32_t maxDirectoryDepth=0);
		DirectoryQuery(const std::filesystem::path& inDirectoryPath, uint32_t maxDirectoryDepth = 0);

		void UpdateQuery(uint32_t maxDirectoryDepth = 0);

		const std::vector< FileQuery>& GetFileQuery();
		const std::vector<DirectoryQuery>& GetDirectoryQuery();

	private :

		const std::filesystem::path directoryPath;
		std::vector<FileQuery> fileQuery;
		std::vector<DirectoryQuery> directoryQuery;
	};
	
}