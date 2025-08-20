#include "stdafx.h"
#include "Title.h"
#include "Game.h"
#include "sound/SoundEngine.h"

Title::Title()
{
	//画像を読み込む。
	spriteRender.Init("Assets/sprite/Town-11.dds", 1920.0f, 1080.0f);
	//文字を設定する。
	fontRender.SetText(L"Bボタンでスタート！");
	fontRender.SetScale(2.0f);
	
	//表示する座標を設定する。
	fontRender.SetPosition({ -700.0f,-100.0f,0.0f });
	
	//表示する色を設定する。
	fontRender.SetColor(g_vec4Black);
	
	//タイトル文字
	cityRender.SetText(L"シティ コイン");
	cityRender.SetScale(4.0f);
	cityRender.SetPosition({ -900.0f,500.0f,0.0f });
	cityRender.SetColor(g_vec4Black);

	coinRender.SetText(L"キャッチャー！");
	coinRender.SetScale(4.0f);
	coinRender.SetPosition({ -600.0f,300.0f,0.0f });
	coinRender.SetColor(g_vec4Black);

	qazRender.SetText(L"操作説明");
	qazRender.SetScale(2.0f);
	qazRender.SetPosition({ 300.0f,100.0f,0.0f });
	qazRender.SetColor(g_vec4Black);

	wsxRender.SetText(L"左スティックで移動");
	wsxRender.SetScale(1.0f);
	wsxRender.SetPosition({ 300.0f,0.0f,0.0f });
	wsxRender.SetColor(g_vec4Black);

	edcRender.SetText(L"右スティックで周りを見渡す");
	edcRender.SetScale(1.0f);
	edcRender.SetPosition({ 300.0f,-60.0f,0.0f });
	edcRender.SetColor(g_vec4Black);

	rfvRender.SetText(L"Aボタンでジャンプ");
	rfvRender.SetScale(1.0f);
	rfvRender.SetPosition({ 300.0f,-120.0f,0.0f });
	rfvRender.SetColor(g_vec4Black);

	//タイトルのBGMを読み込む。
	g_soundEngine->ResistWaveFileBank(5, "Assets/sound/Title.wav");
	//BGMの再生
	titleBGM = NewGO<SoundSource>(5);
	titleBGM->Init(5);
	titleBGM->Play(true);

	//wchar_t positionText[128];

	//// プレイヤーの位置を取得（仮定: Vector3 型）
	//Vector3 playerPos = m_player->GetPosition();

	//swprintf_s(
	//	positionText, 128,
	//	L"位置: (%.1f, %.1f, %.1f)",
	//	playerPos.x, playerPos.y, playerPos.z
	//);

	//// 描画に使用するのは tgbRender
	//m_tgbRender.SetText(positionText);
	//m_tgbRender.SetPosition({ 200.0f, 450.0f, 100.0f });
	//m_tgbRender.SetScale(1.5f);
	//m_tgbRender.SetColor(g_vec4Yellow);


}

Title::~Title()
{

}

void Title::Update()
{
	if (g_pad[0]->IsTrigger(enButtonB))
	{
		g_soundEngine->ResistWaveFileBank(7, "Assets/sound/Push.wav");
		PushBGM = NewGO<SoundSource>(7);
		PushBGM->Init(7);
		PushBGM->Play(false);

		NewGO<Game>(0,"game");
		DeleteGO(this);
		DeleteGO(titleBGM);
	}
}

void Title::Render(RenderContext& rc)
{
	//画像を描画する
	spriteRender.Draw(rc);
	//フォントを描画する。
	fontRender.Draw(rc);
	cityRender.Draw(rc);
	coinRender.Draw(rc);
	qazRender.Draw(rc);
	wsxRender.Draw(rc);
	edcRender.Draw(rc);
	rfvRender.Draw(rc);
}
