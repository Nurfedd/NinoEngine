#pragma once
#include "service.hpp"
#include "FileSystem.hpp"
#include <filesystem>
#include <unordered_map>
#include <optional>

namespace FileSystem
{
	class NINO_FILESYSTEM_API FileService : public Core::Service
	{
	public :
		void AddVirtualPathDirectory(const std::filesystem::path& virtualPath, const std::filesystem::path& realPath);
		
	private :
		// Get real path from virtual
		std::optional<std::filesystem::path> ResolveVirtualPath(const std::filesystem::path& virtualPath);
		std::optional<std::filesystem::path> GetVirtualPartOfPath(const std::filesystem::path& virtualPath);
		std::filesystem::path GetSafeVirtualPath(const std::filesystem::path& virtualPath);
	private :
		
		// key is virtual, value is real path
		std::unordered_map< std::filesystem::path, std::filesystem::path> virtualPaths;
	};
}
