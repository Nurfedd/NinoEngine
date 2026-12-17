#include "file_query.hpp"
#include "assertion_macros.hpp"
namespace FileSystem
{

	std::optional<DirectoryQuery> DirectoryQuery::Create(const std::filesystem::path& inDirectoryPath, uint32_t maxDirectoryDepth)
	{
		if (!std::filesystem::exists(inDirectoryPath) || !std::filesystem::is_directory(inDirectoryPath))
		{
			return std::nullopt;
		}
		return DirectoryQuery(inDirectoryPath, maxDirectoryDepth);
	}

	DirectoryQuery::DirectoryQuery(const std::filesystem::path& inDirectoryPath, uint32_t maxDirectoryDepth)
		: directoryPath(inDirectoryPath)
	{
		check(std::filesystem::exists(inDirectoryPath) && std::filesystem::is_directory(inDirectoryPath));
		UpdateQuery(maxDirectoryDepth);
	}

	void DirectoryQuery::UpdateQuery(uint32_t maxDirectoryDepth)
	{
		fileQuery.clear();
		directoryQuery.clear();

		bool canDirectoryQuery = maxDirectoryDepth > 0;
		for (const auto& entry : std::filesystem::directory_iterator(directoryPath)) {
			if (std::filesystem::is_regular_file(entry.path()))
			{
				FileQuery newFileQuery(entry.path());
				fileQuery.push_back(newFileQuery);
			}
			else if (canDirectoryQuery && std::filesystem::is_directory(directoryPath))
			{
				DirectoryQuery newDirectoryQuery(entry.path(), maxDirectoryDepth - 1);
				directoryQuery.push_back(newDirectoryQuery);
			}
		}
	}
	inline const std::vector<FileQuery>& DirectoryQuery::GetFileQuery()
	{
		return fileQuery;
	}

	inline const std::vector<DirectoryQuery>& DirectoryQuery::GetDirectoryQuery()
	{
		return directoryQuery;
	}

	std::optional<FileQuery> FileQuery::Create(const std::filesystem::path& inFilePath)
	{
		if (!std::filesystem::exists(inFilePath) || !std::filesystem::is_regular_file(inFilePath))
		{
			return std::nullopt;
		}
		return FileQuery(inFilePath);
	}

	FileQuery::FileQuery(const std::filesystem::path& inFilePath)
		: filePath(inFilePath),
		extension(inFilePath.extension().string()),
		lastWriteTime(std::filesystem::last_write_time(inFilePath))
	{
		check(std::filesystem::exists(inFilePath) && std::filesystem::is_regular_file(inFilePath));
	}
	
	bool FileQuery::UpdateLastSavedTime(std::filesystem::file_time_type& lastTime)
	{
		lastTime = std::filesystem::last_write_time(filePath);
		std::filesystem::file_time_type oldTime = std::exchange(lastWriteTime, lastTime);
		return oldTime != lastWriteTime;
	}
	inline std::filesystem::path FileQuery::GetFilePath() const
	{
		return filePath;
	}

	inline std::string FileQuery::GetFileExtension() const
	{
		return extension;
	}

	inline std::filesystem::file_time_type FileQuery::GetFileLastWriteTime() const
	{
		return lastWriteTime;
	}
}