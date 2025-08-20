#pragma once
#include "sound/SoundSource.h"

class Game;
class Player;
class GameClear : public IGameObject
{
public:
	GameClear();
	~GameClear();
	//更新処理
	void Update();
	//描画処理
	void Render(RenderContext& rc);

	int saveStarCount = 0;
	int countTime = 0;
	int saveTime = 0;

	//メンバ変数。
	SoundSource* startBGM;
	SpriteRender spriteRender;
	Player* m_player;
	FontRender zaqRender;
	FontRender xswRender;
	FontRender cdeRender;
	FontRender vfrRender;
	FontRender bgtRender;
	FontRender mjuRender;
	FontRender m_TimeRender;
	FontRender m_SecRender;
	FontRender m_AllRender;
	FontRender m_NiceRender;
	SoundSource* finalBGM;
	bool Start();
	//Player* m_player;
	//float m_timer;
};

