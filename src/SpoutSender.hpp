#pragma once

#include "plugin.hpp"
#include "../dep/spout/SpoutLibrary.h"

namespace theia {

// One sender per Output. Only call with Rack's OpenGL context current.
struct SpoutSender {
	HMODULE library = nullptr;
	SPOUTHANDLE sender = nullptr;
	std::string name;

	SpoutSender() = default;
	SpoutSender(const SpoutSender&) = delete;
	SpoutSender& operator=(const SpoutSender&) = delete;
	~SpoutSender() { close(); }

	void close() {
		if (sender) {
			sender->ReleaseSender();
			sender->Release();
			sender = nullptr;
		}
		if (library) {
			FreeLibrary(library);
			library = nullptr;
		}
		name.clear();
	}

	// Return an error for the status display. No pixel readback or audio thread work.
	const char* publish(GLuint texture, int width, int height) {
		if (!sender) {
			auto path = rack::string::UTF8toUTF16(asset::plugin(pluginInstance, "dep/spout/SpoutLibrary.dll"));
			library = LoadLibraryExW(path.c_str(), nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
			if (!library)
				return "Spout DLL unavailable";
			using Factory = SPOUTHANDLE (WINAPI*)();
			auto create = reinterpret_cast<Factory>(reinterpret_cast<void*>(GetProcAddress(library, "GetSpout")));
			if (!create || !(sender = create()))
				return "Spout initialization failed";
			sender->SetSenderName("Theia");
		}
		if (!sender->SendTexture(texture, GL_TEXTURE_2D, width, height, true))
			return "Spout send failed";
		if (name.empty())
			name = sender->GetName();
		return nullptr;
	}
};

} // namespace theia
