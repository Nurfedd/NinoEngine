#include "archive.hpp"
#include "nino_core.hpp"

namespace BinarySerializer
{

	Archive Archive::CreateWriter(uint32_t version)
	{
		return Archive(version);
	}
	Archive Archive::CreateReader(const std::vector<uint8_t>& bytes)
	{
		return Archive(bytes);
	}
	Archive::Archive(uint32_t version) : isWriting(true), archiveVersion(version)
	{
		RawWrite(&version, sizeof(size_t));
	}

	Archive::Archive(const std::vector<uint8_t>& bytes) : isWriting(false)
	{
		bytesBuffer = bytes;
	}

	size_t Archive::Remaining() const
	{
		return bytesBuffer.size() - currentElement;
	}
	bool Archive::IsWriter() const
	{
		return isWriting;
	}
	bool Archive::IsReader() const
	{
		return !isWriting;
	}

	void Archive::RawWrite(const void* p, size_t size)
	{
		checkf(isWriting, "Archive: Write called on a reader");
		const std::uint8_t* bytes = static_cast<const std::uint8_t*>(p);
		bytesBuffer.insert(bytesBuffer.end(), bytes, bytes + size);
		currentElement += size;
	}
	void Archive::RawRead(void* p, size_t size)
	{
		checkf(!isWriting, "Archive: Read called on a writer");
		p = bytesBuffer.data() + size;
		currentElement += size;
	}
}