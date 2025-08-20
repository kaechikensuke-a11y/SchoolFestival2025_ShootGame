#pragma once
#include "sound/SoundSource.h"
class Player;
//タイトル
class Title:public IGameObject
{
public:
	Title();
	~Title();
	//描画関数。
	void Render(RenderContext& rc);
	//更新処理
	void Update();

	//スプライトレンダー。
	SpriteRender spriteRender;
	//タイトルのBGM。
	SoundSource* titleBGM;
	SoundSource* PushBGM;
	//フォントレンダー。
	FontRender fontRender;
	FontRender cityRender;
	FontRender coinRender;
	FontRender qazRender;
	FontRender wsxRender;
	FontRender edcRender;
	FontRender rfvRender;
	//FontRender tgbRender;
};

