#pragma once
#include "plugin.hpp"

/** Saves and restores the GL state Rack and NanoVG rely on around our raw GL work. */
struct GLStateGuard {
	GLint fbo = 0, prog = 0, activeTex = 0;
	GLStateGuard() {
		glGetIntegerv(GL_FRAMEBUFFER_BINDING, &fbo);
		glGetIntegerv(GL_CURRENT_PROGRAM, &prog);
		glGetIntegerv(GL_ACTIVE_TEXTURE, &activeTex);
		glPushAttrib(GL_ALL_ATTRIB_BITS);
		glPushClientAttrib(GL_CLIENT_ALL_ATTRIB_BITS);
	}
	~GLStateGuard() {
		glPopClientAttrib();
		glPopAttrib();
		glUseProgram(prog);
		glBindFramebuffer(GL_FRAMEBUFFER, fbo);
		glActiveTexture(activeTex);
	}
};
