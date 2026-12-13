#include "file_service.hpp"
#include "assertion_macros.hpp"

namespace FileSystem
{
	void FileService::AddVirtualPathDirectory(const std::filesystem::path& virtualPath, const std::filesystem::path& realPath)
	{
		check(!virtualPath.empty());
		check(!realPath.empty());

		std::filesystem::path safeVirtualPath = GetSafeVirtualPath(virtualPath);
		std::filesystem::path root = std::filesystem::absolute(realPath).lexically_normal();

		virtualPaths[safeVirtualPath] = std::move(root);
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