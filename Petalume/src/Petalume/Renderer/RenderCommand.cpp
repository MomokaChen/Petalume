#include "plpch.h"
#include "RenderCommand.h"

#include "Platform/OpenGL/OpenGLRendererAPI.h"

namespace Petalume {

	RendererAPI* RenderCommand::s_RendererAPI = new OpenGLRendererAPI;

}