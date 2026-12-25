#include <glad.h>
#include <GLFW/glfw3.h>

#include "Scene.h"
#include "SetupHandler.h"

#ifdef PROJECT_ROOT_DIR //Defined by CMake, Visual Studio already starts in the project folder.
#include <filesystem>
#endif

#define WIDTH 800
#define HEIGHT 800

int main() {
#ifdef PROJECT_ROOT_DIR
	std::error_code error;
	std::filesystem::current_path(PROJECT_ROOT_DIR, error); //Shaders are loaded with relative paths.
#endif

	SetupHandler* setupHandler = new SetupHandler();
	if (!setupHandler->Build(WIDTH, HEIGHT))
	{
		delete setupHandler;
		return 1;
	}

	Scene* scene = new Scene(setupHandler->GetWindowPtr());

	setupHandler->SetScene(scene);

	setupHandler->AddRenderFunction(std::bind(&Scene::Update, scene));
	setupHandler->AddRenderFunction(std::bind(&Scene::Draw, scene));

	setupHandler->BeginRenderLoop();

	//The scene frees OpenGL objects, so it has to go before the window does.
	delete scene;
	glfwTerminate();
	delete setupHandler;
	return 0;
}
