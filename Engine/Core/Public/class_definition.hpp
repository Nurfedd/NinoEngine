#pragma once

#define NINO_MOVE_ONLY(Class)\
	Class(const Class&) = delete; \
	Class& operator=(const Class&) = delete; \
	Class(Class&&) = default; \
	Class& operator=(Class&&) = default;