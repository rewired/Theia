#pragma once
#include "SpoutApi.hpp"
#include "GLStateGuard.hpp"

namespace theia {

// UI thread only. Source samples row zero at the top, like a loaded image.
struct SpoutReceiver : SpoutApi {
	GLuint texture = 0;
	unsigned width = 0, height = 0;
	const char* error = nullptr;

	~SpoutReceiver() { close(); }

	void close() {
		if (api) {
			GLStateGuard guard;
			api->ReleaseReceiver();
			reset();
		}
		if (texture)
			glDeleteTextures(1, &texture);
		texture = width = height = 0;
		error = nullptr;
	}

	GLuint receive(const std::string& name, bool flip) {
		if (error)
			return 0;
		GLStateGuard guard;
		if (!api) {
			error = open();
			if (error)
				return 0;
			api->SetReceiverName(name.c_str());
		}
		glActiveTexture(GL_TEXTURE0);
		glBindFramebuffer(GL_FRAMEBUFFER, 0);
		// The first call after a handle change reports the new dimensions.
		for (int attempt = 0; attempt < 2; ++attempt) {
			bool ok = api->ReceiveTexture(texture, GL_TEXTURE_2D, flip);
			if (!api->IsUpdated()) {
				const char* connected = ok && api->IsConnected() ? api->GetSenderName() : nullptr;
				if (connected && name == connected)
					return texture;
				return 0;
			}
			width = api->GetSenderWidth();
			height = api->GetSenderHeight();
			GLint limit = 0;
			glGetIntegerv(GL_MAX_TEXTURE_SIZE, &limit);
			if (!width || !height || width > unsigned(limit) || height > unsigned(limit)) {
				error = "Unsupported size";
				return 0;
			}
			if (!texture)
				glGenTextures(1, &texture);
			glBindTexture(GL_TEXTURE_2D, texture);
			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
			glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, nullptr);
			GLint allocatedWidth = 0, allocatedHeight = 0;
			glGetTexLevelParameteriv(GL_TEXTURE_2D, 0, GL_TEXTURE_WIDTH, &allocatedWidth);
			glGetTexLevelParameteriv(GL_TEXTURE_2D, 0, GL_TEXTURE_HEIGHT, &allocatedHeight);
			if (allocatedWidth != GLint(width) || allocatedHeight != GLint(height)) {
				error = "Texture unavailable";
				return 0;
			}
			glBindTexture(GL_TEXTURE_2D, 0);
		}
		return 0;
	}
};

} // namespace theia
