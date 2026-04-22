#include "main.h"
#include "Scene.h"

void Scene::Draw2D()
{
	player.Draw();
}

void Scene::Update()
{
	player.Update();
}

void Scene::Init()
{
	player.Init();
}

void Scene::Release()
{
	player.Release();
}

void Scene::ImGuiUpdate()
{
	return;

	ImGui::SetNextWindowPos(ImVec2(20, 20), ImGuiSetCond_Once);
	ImGui::SetNextWindowSize(ImVec2(200, 100), ImGuiSetCond_Once);

	// デバッグウィンドウ
	if (ImGui::Begin("Debug Window"))
	{
		ImGui::Text("FPS : %d", APP.m_fps);
	}
	ImGui::End();
}
