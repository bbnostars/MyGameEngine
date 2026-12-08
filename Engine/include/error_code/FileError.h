#pragma once
#include <system_error>

namespace MyEngine::ErrorCode
{
	enum class FileError
	{
		Success = 0,
		PathNotFound,
		PathNameTooLong,
		FileNotFound
	};	

	std::error_code make_error_code(FileError fileError);
}

namespace std
{
	template <>
	struct is_error_code_enum<MyEngine::ErrorCode::FileError> : true_type {};
}