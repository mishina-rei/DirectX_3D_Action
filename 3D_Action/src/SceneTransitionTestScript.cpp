#include "SceneTransitionTestScript.h"
#include "Archive.h"
#include "EngineTime.h"
#include "SceneManager.h"
#include "MeshRenderer.h"
#include "Transform.h"
#include "EditorUI.h"
#include "Input.h"

void SceneTransitionTestScript::OnCreate()
{
    elapsedTime = 0.0f;
    hasRequestedSceneLoad = false;

	int idleAnimationIndex = GetComponent<MeshRenderer>().model.get()->GetAnimationIndexByName("Idle");

	//GetComponent<Transform>().scale = { 100.0f, 100.0f, 100.0f }; // FBXのスケール安定しない

	DEBUG_LOG("Idle Animation Index: " + std::to_string(idleAnimationIndex));

	if (idleAnimationIndex >= 0)
        GetComponent<MeshRenderer>().model.get()->PlayAnimation(idleAnimationIndex);
}

void SceneTransitionTestScript::Update()
{
    GetComponent<MeshRenderer>().model.get()->Update(Time::GetDeltaTime());

    if (hasRequestedSceneLoad || targetScene.empty())
    {
        return;
    }

    if (IsKeyTrigger(VK_SPACE))
    {
        int idleAnimationIndex = GetComponent<MeshRenderer>().model.get()->GetAnimationIndexByName("Dodge_Roll");

        DEBUG_LOG("Idle Animation Index: " + std::to_string(idleAnimationIndex));

        if (idleAnimationIndex >= 0)
            GetComponent<MeshRenderer>().model.get()->CrossFadeAnimation(idleAnimationIndex);
    }

    elapsedTime += Time::GetDeltaTime();
    if (elapsedTime >= delaySeconds)
    {
        hasRequestedSceneLoad =
            SceneManager::GetInstance().RequestSceneLoad(targetScene);
    }
}

void SceneTransitionTestScript::SaveSettings(JsonWriteArchive& archive)
{
    archive.Property("TargetScene", targetScene);
    archive.Property("DelaySeconds", delaySeconds);
}

void SceneTransitionTestScript::LoadSettings(JsonReadArchive& archive)
{
    archive.Property("TargetScene", targetScene);
    archive.Property("DelaySeconds", delaySeconds);
    if (delaySeconds < 0.0f)
    {
        delaySeconds = 0.0f;
    }
}

#if WITH_EDITOR
// エディタ上でのみ設定UIを描画する
void SceneTransitionTestScript::DrawSettings(ImGuiArchive& archive)
{
    archive.Property("TargetScene", targetScene);
    archive.Property("DelaySeconds", delaySeconds);
    if (delaySeconds < 0.0f)
    {
        delaySeconds = 0.0f;
    }
}
#endif
