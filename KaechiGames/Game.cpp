#include "stdafx.h"
#include "Game.h"
#include "BackGround.h"
#include "Player.h"
#include "GameCamera.h"
#include "Star.h"
#include "MovingObject.h"
#include "GameClear.h"
//スカイキューブ　空。
#include "nature/SkyCube.h"
namespace
{
	Vector3 BACKGROUND_SCALE = Vector3(0.7f, 1.0f, 0.7f);
}

Game::Game()
{
	//プレイヤーのオブジェクトを作る。
	m_player = NewGO<Player>(0, "player");

	//ゲームカメラのオブジェクトを作る。
	m_gameCamera = NewGO<GameCamera>(0, "gamecamera");

	//背景のオブジェクトを作る。
	m_ground = NewGO<BackGround>(0);

	//エレベーターのオブジェクトを作る
	MovingObject* movingObject1 = NewGO<MovingObject>(0, "movingObject");
	movingObject1->m_position = { -1800.0f,320.0f,-1380.0f };

	g_soundEngine->ResistWaveFileBank(6, "Assets/sound/Game.wav");
	GameBGM = NewGO<SoundSource>(6);
	GameBGM->Init(6);
	GameBGM->Play(true);




}

Game::~Game()
{
	//プレイヤーを削除する。
	DeleteGO(m_player);
	//ゲームカメラを削除する。
	DeleteGO(m_gameCamera);
	//背景を削除する。
	DeleteGO(m_ground);

	DeleteGO(GameBGM);

	DeleteGO(m_movingObject);
	

	for (auto star : FindGOs<Star>("star")) {
		DeleteGO(star);
	}

	/*while (stars.size() >= 1) {
		DeleteGO(*stars.begin());
		stars.erase(stars.begin());
	}*/
	//stars.clear();
}

bool Game::Start()
{
	MakeStar({ 350.0f, 290.0f, 310.0f });
	MakeStar({ 600.0f,330.0f,-330.0f });
	MakeStar({ -1400.0f,0.0f,-600.0f });
	MakeStar({ -216.0f,2337.0f,934.0f });
	MakeStar({ -156.0f,2337.0f,934.0f });
	MakeStar({ -1420.0f,0.0f,100.0f });
	MakeStar({ 550.0f,0.0f,-550.0f });
	MakeStar({ -2000.0f,0.0f,400.0f });
	MakeStar({ -1600.0f,800.0f,-600.0f });
	MakeStar({ -1600.0f,500.0f,200.0f });
	MakeStar({ -106.0f,2337.0f,934.0f });
	MakeStar({ -1500.0f,0.0f,500.0f });
	MakeStar({ 360.0f,0.0f,180.0f });
	MakeStar({ 360.0f,0.0f,-620.0f });
	MakeStar({ -1270.0f,0.0f,-1130.0f });
	MakeStar({ -1800.0f,25.0f,-1400.0f });
	MakeStar({ -2188.0f,623.0f,-804.0f });
	MakeStar({ -1685.0f,0.0f,1291.0f });
	MakeStar({ 589.0f,0.0f,1194.0f });
	MakeStar({ 606.0f,0.0f,332.0f });
	MakeStar({ 458.0f,0.0f,-1238.0f });
	MakeStar({ -2266.0f,0.0f,-827.0f });
	MakeStar({ -700.0f,129.0f,687.0f });
	MakeStar({ -690.0f,293.0f,1193.0f });
	MakeStar({ -471.0f,437.0f,1503.0f });
	MakeStar({ 51.0f,594.0f,1496.0f });
	MakeStar({ 323.0f,768.0f,1226.0f });
	MakeStar({ 320.0f,922.0f,732.0f });
	MakeStar({ 85.0f,1087.0f,430.0f });
	MakeStar({ -436.0f,1221.0f,432.0f });
	MakeStar({ -698.0f,1375.0f,715.0f });
	MakeStar({ -693.0f,1538.0f,1222.0f });
	MakeStar({ -458.0f,1700.0f,1475.0f });
	MakeStar({ 95.0f,1865.0f,1523.0f });
	MakeStar({ 325.0f,2016.0f,1254.0f });
	MakeStar({ 324.0f,2156.0f,727.0f });
	MakeStar({ 71.0f,2266.0f,461.0f });
	MakeStar({ 529.0f,702.0f,57.0f });

	InitSky();
	//PhysicsWorld::GetInstance()->EnableDrawDebugWireFrame();

	restStarCount = popStarCount;

	return true;
}

//更新処理。
void Game::Update()
{
	m_timer -= g_gameTime->GetFrameDeltaTime();
	int minute = (int)m_timer / 60;
	int sec = (int)m_timer % 60;

	wchar_t text[256];
	swprintf_s(text, 256, L"残り時間 : %02d:%02d", minute, sec);
	m_yhnRender.SetText(text);
	m_yhnRender.SetPosition({ 0.0f, 480.0f, 0.0f });
	m_yhnRender.SetScale(2.0f);
	m_yhnRender.SetColor(g_vec4White);

	if (m_player->getStarCount == popStarCount or m_timer <= 0)
	{
	GameClear* gameClear = NewGO<GameClear>(0, "gameclear");
	gameClear->saveStarCount = m_player->getStarCount;
	gameClear->countTime = minute;
	gameClear->saveTime = sec;
	DeleteGO(this);
	
	}

	
}

void Game::Render(RenderContext& rc)
{
	wchar_t positionText[128];

	swprintf(positionText, 128, L"残りのコイン : %d", restStarCount);

	m_tgbRender.SetText(positionText);
	m_tgbRender.SetPosition({ -950.0f,480.0f,100.0f });
	m_tgbRender.SetScale(1.5f);
	m_tgbRender.SetColor(g_vec4Yellow);
	m_tgbRender.Draw(rc);
	m_yhnRender.Draw(rc);
}

void Game::MakeStar(const Vector3& pos)
{
	Star* star = NewGO<Star>(0, "star");
	star->position = pos;
	popStarCount++;
	stars.push_back(star);
}

void Game::InitSky()
{
	//現在の空を破棄。
	DeleteGO(m_skyCube);

	m_skyCube = NewGO<SkyCube>(0, "skycube");
	m_skyCube->SetType((EnSkyCubeType)m_skyCubeType);

	//環境光の計算のためのIBLテクスチャをセットする。
	g_renderingEngine->SetAmbientByIBLTexture(m_skyCube->GetTextureFilePath(), 0.1f);
}

