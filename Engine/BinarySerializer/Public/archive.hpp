#pragma once
#include "BinarySerializer.hpp"
#include <cstddef>
#include <cstdint>
#include <stdexcept>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>
#include <filesystem>

namespace BinarySerializer
{
	namespace detail
	{
		template<class T, class Ar>
		concept HasReadMember = requires(T & t, Ar & ar)
		{
			t.Read(ar);
		};

		template<class T, class Ar>
		concept HasWriteMember = requires(const T& t, Ar & ar)
		{
			t.Write(ar);
		};

		// Raw = can be copied as bytes:
		// trivially copyable, not a pointer, and no custom Read/Write.
		template<class T, class Ar>
		inline constexpr bool IsRaw =
			std::is_trivially_copyable_v<std::remove_cvref_t<T>>
			&& !std::is_pointer_v<std::remove_cvref_t<T>>
			&& !HasWriteMember<std::remove_cvref_t<T>, Ar>
			&& !HasReadMember<std::remove_cvref_t<T>, Ar>;
	}

	// used to read and write bytes, doesn't support endianness
	class NINO_BINARYSERIALIZER_API Archive
	{
	public:
		static Archive CreateWriter(uint32_t version);
		static Archive CreateReader(const std::vector<uint8_t>& bytes);

		Archive(uint32_t version);
		Archive(const std::vector<uint8_t>& bytes);

		size_t Remaining() const;
		bool IsWriter() const;
		bool IsReader() const;
		const std::vector<uint8_t>& GetBytes() const { return bytesBuffer; }

		uint32_t GetVersion() const { return archiveVersion; }
		void SetVersion(uint32_t version) { archiveVersion = version; }

		// ------------------------------------------------------------ Write
		template<typename T>
		void Write(const T& value)
		{
			if constexpr (detail::HasWriteMember<T, Archive>)
			{
				value.Write(*this);
			}
			else
			{
				static_assert(detail::IsRaw<T, Archive>,
					"Write<T>: T must be trivially copyable (no pointers) or provide 'void Write(Archive&) const'.");
				RawWrite(&value, sizeof(T));
			}
		}

		void Write(const std::string& value)
		{
			Write<uint64_t>(value.size());
			RawWrite(value.data(), value.size());
		}

		template<typename T>
		void Write(const std::vector<T>& value)
		{
			static_assert(!std::is_same_v<T, bool>, "vector<bool> is not supported");
			Write<uint64_t>(value.size());
			if constexpr (detail::IsRaw<T, Archive>)
				RawWrite(value.data(), value.size() * sizeof(T)); // one block copy
			else
				for (const T& element : value)
					Write(element);
		}

		// ------------------------------------------------------------ Read
		template<typename T>
		void Read(T& value)
		{
			if constexpr (detail::HasReadMember<T, Archive>)
			{
				value.Read(*this);
			}
			else
			{
				static_assert(detail::IsRaw<T, Archive>,
					"Read<T>: T must be trivially copyable (no pointers) or provide 'void Read(Archive&)'.");
				RawRead(&value, sizeof(T));
			}
		}

		void Read(std::string& value)
		{
			uint64_t size = 0;
			Read(size);
			if (size > Remaining())
				throw std::runtime_error("Archive: string size exceeds remaining data");
			value.resize(static_cast<size_t>(size));
			RawRead(value.data(), value.size());
		}

		template<typename T>
		void Read(std::vector<T>& value)
		{
			static_assert(!std::is_same_v<T, bool>, "vector<bool> is not supported");
			uint64_t count = 0;
			Read(count);
			if constexpr (detail::IsRaw<T, Archive>)
			{
				if (count > Remaining() / sizeof(T))
					throw std::runtime_error("Archive: vector size exceeds remaining data");
				value.resize(static_cast<size_t>(count));
				RawRead(value.data(), value.size() * sizeof(T));
			}
			else
			{
				if (count > Remaining())
					throw std::runtime_error("Archive: vector size exceeds remaining data");
				value.resize(static_cast<size_t>(count));
				for (T& element : value)
					Read(element);
			}
		}

	private:
		void RawWrite(const void* p, size_t size);
		void RawRead(void* p, size_t size);

	private:
		std::vector<uint8_t> bytesBuffer;
		size_t currentElement = 0;
		uint32_t archiveVersion = 0;
		bool isWriting = false;
	};
}