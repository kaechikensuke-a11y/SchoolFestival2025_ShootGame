#include "stdafx.h"
#include "GameClear.h"
#include "Title.h"
#include "Game.h"
#include "player.h"
GameClear::GameClear()
{
	//画像の読み込み
	//spriteRender.Init("Assets/sprite/GameClear.dds", 1920.0f, 1080.0f);

	//m_player = FindGO<Player>("player");

	zaqRender.SetText(L"終了！！");
	zaqRender.SetScale(1.5f);
	zaqRender.SetPosition({ 500.0f,250.0f,0.0f });
	zaqRender.SetColor(g_vec4White);

	g_soundEngine->ResistWaveFileBank(9, "Assets/sound/Final.wav");
	startBGM = NewGO<SoundSource>(9);
	startBGM->Init(9);
	startBGM->Play(false);
	//m_player->FindGO<Player>("player");
	

	



}

GameClear::~GameClear()
{

}

bool GameClear::Start()
{
	//画像の読み込み
	spriteRender.Init("Assets/sprite/GameOver.DDS", 1920.0f, 1080.0f);
	wchar_t positionText[128];

	swprintf(positionText, 128, L"取得したコイン : %d", saveStarCount);

	xswRender.SetText(positionText);
	xswRender.SetPosition({ 370.0f,180.0f,0.0f });
	xswRender.SetScale(1.0f);
	xswRender.SetColor(g_vec4Yellow);

	vfrRender.SetText(L"Aボタンでタイトルに戻る");
	vfrRender.SetScale(1.0f);
	vfrRender.SetPosition({ 370.0f,-170.0f,0.0f });
	vfrRender.SetColor(g_vec4White);

	//wchar_t text[256];
	//swprintf_s(text, 256, L"残り時間 : %02d:%02d", minute, sec);
	//bgtRender.SetText(text);
	//bgtRender.SetPosition({ 0.0f, 480.0f, 0.0f });
	//bgtRender.SetScale(2.0f);
	//bgtRender.SetColor(g_vec4White);

	mjuRender.SetText(L"残り時間");
	mjuRender.SetScale(1.0f);
	mjuRender.SetPosition({ 370.0f,130.0f,0.0f });
	mjuRender.SetColor(g_vec4White);


	wchar_t minitsText[128];

	swprintf(minitsText, 128, L" %d:", countTime);

	m_TimeRender.SetText(minitsText);
	m_TimeRender.SetPosition({ 370.0f,80.0f,0.0f });
	m_TimeRender.SetScale(1.5f);
	m_TimeRender.SetColor(g_vec4Yellow);

	wchar_t secText[128];

	swprintf(secText, 128, L" %02d", saveTime);

	m_SecRender.SetText(secText);
	m_SecRender.SetPosition({ 430.0f,80.0f,0.0f });
	m_SecRender.SetScale(1.5f);
	m_SecRender.SetColor(g_vec4Yellow);

	if (saveStarCount >= 37)
	{
		m_AllRender.SetText(L"All Get!!");
		m_AllRender.SetScale(1.5f);
		m_AllRender.SetPosition({ 370.0f,20.0f,0.0f });
		m_AllRender.SetColor(g_vec4White);

		m_NiceRender.SetText(L"おめでとう！");
		m_NiceRender.SetScale(1.5f);
		m_NiceRender.SetPosition({ 370.0f,-40.0f,0.0f });
		m_NiceRender.SetColor(g_vec4White);
	}

	return true;
}

//更新処理
void GameClear::Update()
{
	
		//Aボタンが押されたら。
		if (g_pad[0]->IsTrigger(enButtonA))
		{
			//タイトルオブジェクトを作る
			NewGO<Title>(0, "title");
			g_soundEngine->ResistWaveFileBank(8, "Assets/sound/Rstart.wav");
			startBGM = NewGO<SoundSource>(8);
			startBGM->Init(8);
			startBGM->Play(false);
			//自身を削除する
			DeleteGO(this);
		}
}
//描画処理
void GameClear::Render(RenderContext& rc)
{
	spriteRender.Draw(rc);
	zaqRender.Draw(rc);
	xswRender.Draw(rc);
	bgtRender.Draw(rc);
	vfrRender.Draw(rc);
	mjuRender.Draw(rc);
	m_TimeRender.Draw(rc);
	m_SecRender.Draw(rc);
	m_AllRender.Draw(rc);
	m_NiceRender.Draw(rc);
}
