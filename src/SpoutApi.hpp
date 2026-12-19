#pragma once

#include "plugin.hpp"
#include "../dep/spout/SpoutLibrary.h"

namespace theia {

// Keep the DLL loaded until the last call on its interface.
struct SpoutApi {
	HMODULE library = nullptr;
	SPOUTHANDLE api = nullptr;
	SpoutApi() = default;
	SpoutApi(const SpoutApi&) = delete;
	SpoutApi& operator=(const SpoutApi&) = delete;
	~SpoutApi() { reset(); }

	void reset() {
		if (api) {
			api->Release();
			api = nullptr;
		}
		if (library) {
			FreeLibrary(library);
			library = nullptr;
		}
	}

	const char* open() {
		reset();
		auto path = rack::string::UTF8toUTF16(asset::plugin(pluginInstance, "dep/spout/SpoutLibrary.dll"));
		library = LoadLibraryExW(path.c_str(), nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
		if (!library)
			return "Spout DLL unavailable";
		// Only use C-compatible method signatures across the MinGW/MSVC boundary.
		using Factory = SPOUTHANDLE (WINAPI*)();
		auto create = reinterpret_cast<Factory>(reinterpret_cast<void*>(GetProcAddress(library, "GetSpout")));
		if (!create || !(api = create()))
			return "Spout initialization failed";
		return nullptr;
	}
};

} // namespace theia
