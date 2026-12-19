#pragma once
#include "SpoutApi.hpp"

namespace theia {

struct SpoutSender : SpoutApi {
	std::string name;
	~SpoutSender() { close(); }

	void close() {
		if (api)
			api->ReleaseSender();
		reset();
		name.clear();
	}

	const char* publish(GLuint texture, int width, int height) {
		if (!api) {
			if (auto error = open())
				return error;
			api->SetSenderName("Theia");
		}
		if (!api->SendTexture(texture, GL_TEXTURE_2D, width, height, true))
			return "Spout send failed";
		if (name.empty())
			name = api->GetName();
		return nullptr;
	}
};

} // namespace theia
