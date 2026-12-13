#pragma once

#include "Window.h"
#include "Renderer.h"
#include "RenderImpl.h"

#include <imgui.h>
#include <misc/cpp/imgui_stdlib.h>

#include <iostream>

#include <rmlUiBackend/RmlUi_Renderer_VK.h>
#include <rmlUiBackend/RmlUi_Platform_GLFW.h>

namespace VGF
{

	class Gui
	{
	public:
		Gui(const Window& window);
		~Gui();

        void NewFrame(const Window& window);
		void Render();

		inline static ImGuiIO* io;

		inline static std::unique_ptr<Rml::SystemInterface> sysInterface;
		inline static std::unique_ptr<RenderInterface_VK> renderInterface;
		static inline Rml::Context* context;

	private:
		GuiImpl* impl;
	};
}