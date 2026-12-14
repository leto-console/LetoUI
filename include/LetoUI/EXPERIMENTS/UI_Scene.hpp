/**
 * @brief UI_Scene.hpp
 * @date Dec 11, 2026
 * @author Rakhimov T.
 */

#pragma once

#include <LetoUI/Base/UI_Object.hpp>

#include <SceneManager/IScene.hpp>

NEW_LETO_UI_BEGIN

class UI_Scene : public IScene, public UI_Object
{
protected:
    void AddObject(ISceneObject* object) = delete;

    template <typename Object, typename... Args>
	Object* AddObject(Args... args) = delete;

public:
    UI_Scene(Point2_i size = {}, UI_Object* parent = nullptr, ISceneManager* manager = nullptr)
        : IScene{ manager }, UI_Object{ size, parent }
    {
		Enable();
    }
	virtual ~UI_Scene() = default;

    /**
	 * @brief Главная функция, вызываемая при входе в сцену
	 */
	void MainOnShow() override
	{
        IScene::MainOnShow();
	}

	/**
	 * @brief Главная функция, вызываемая при выходе из сцены
	 */
	void MainOnHide() override
	{
        IScene::MainOnHide();
	}

	/**
	 * @brief Главная функция отрисовки сцены
	 */
	void MainDraw(IScreen& screen) override
	{
        IScene::MainDraw(screen);
		UI_Object::Draw(IScreen::ToHandle(&screen));
	}

	/**
	 * @brief Главная функция фоновой обработки
	 */
	void MainLoop() override
	{
        IScene::MainLoop();
		UI_Object::Loop();
	}

	/**
	 * @brief Главная функция обработки событий
	 */
	bool MainProcessInput(const AppEvent& event) override
	{
		bool b1 = IScene::MainProcessInput(event);
		bool b2 = UI_Object::OnEvent(event);
		return b1 || b2;
	}


};

NEW_LETO_UI_END
