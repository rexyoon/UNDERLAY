#pragma once
#include <windows.h>
#include <filesystem>
#include <thread>
#include "core/Win32Handle.h"
namespace underlay::core {
	class FileWatcher {
		public: 
			FileWatcher(const std::filesystem::path& folder, HWND target, UINT message);
			~FileWatcher();
                        FileWatcher(const FileWatcher&) = delete;
                        FileWatcher& operator=(const FileWatcher&) = delete;
		private:
			void Run();
			UniqueHandle directory_;
                        UniqueHandle stop_;
                        UniqueHandle changed_;
						HWND target_ = nullptr;
						UINT message_ = 0;
                                                std::thread thread_;
	};
}