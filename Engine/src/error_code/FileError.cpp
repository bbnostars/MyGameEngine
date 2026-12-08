#include "error_code/FileError.h"
#include <string>
#include <system_error>

namespace MyEngine::ErrorCode
{
	namespace
	{
		class FileErrorCategory : public std::error_category
		{
		public:
			const char* name() const noexcept override
			{
				return "Engine.filesystem";
			}

			std::string message(int ev) const override
			{
				switch (static_cast<FileError>(ev))
				{
				case FileError::Success:
					return "success";
				case FileError::PathNotFound:
					return "Invalid Path";
				case FileError::PathNameTooLong:
					return "Path length over MAX_PATH on Windows";
				case FileError::FileNotFound:
					return "No such file";
				default:
					return "Unknown file error";
				}
			}
		};

		const std::error_category& FileErrorCategoryInstance()
		{
			static FileErrorCategory _instance;
			return _instance;
		}
	}

	std::error_code make_error_code(FileError fileError)
	{
		return { static_cast<int>(fileError), FileErrorCategoryInstance() };
	}
}

