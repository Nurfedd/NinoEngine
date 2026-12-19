#pragma once

#define NINO_MOVE_ONLY(Class)\
	Class(const Class&) = delete; \
	Class& operator=(const Class&) = delete; \
	Class(Class&&) = default; \
	Class& operator=(Class&&) = default;

#define NINO_MOVE_ONLY_DECL(Class)            \
	Class(const Class&) = delete;             \
	Class& operator=(const Class&) = delete;  \
	Class(Class&&) noexcept;                  \
	Class& operator=(Class&&) noexcept;

#define NINO_MOVE_ONLY_DEF(Class)             \
	Class::Class(Class&&) noexcept = default; \
	Class& Class::operator=(Class&&) noexcept = default;

#define NINO_NO_MOVE_NO_COPY(Class)\
	Class(const Class&) = delete; \
	Class& operator=(const Class&) = delete; \
	Class(Class&&) = delete; \
	Class& operator=(Class&&) = delete;

