#include "stdafx.h"
#include "Star.h"
#include "Player.h"
#include "Game.h"
#include "sound/SoundEngine.h"

Star::Star()
{
	//モデルを読み込む。
	m_CoinRender.Init("Assets/modelData/Coin.tkm");

	//プレイヤーのオブジェクトを探して持ってくる。
	player = FindGO<Player>("player");


}

Star::~Star()
{

}

bool Star::Start()
{
	m_game = FindGO<Game>("game");
	return true;
}

void Star::Update()
{
	//移動処理。
	Move();

	Rotation();

	//絵描きさんの更新処理。
	m_CoinRender.Update();

	//プレイヤーからコインに向かうベクトルを計算。
	Vector3 diff = player->m_position - position;
	//ベクトルの長さが50.0fより小さかったら。
	if (diff.Length() <= 50.0f)
	{
		//コインを取得したら＋１する。
		player->getStarCount++;
		m_game->restStarCount--;


		g_soundEngine->ResistWaveFileBank(2, "Assets/sound/Coin.wav");
		StarBGM = NewGO<SoundSource>(2);
		StarBGM->Init(2);
		StarBGM->Play(false);



		DeleteGO(this);
	}

}

void Star::Move()
{
	//絵描きさんに座標を教える
	m_CoinRender.SetPosition(position);
}

//回転処理。
void Star::Rotation()
{
	//回転を加算する。
	rotation.AddRotationDegY(10.0f);

	//絵描きさんに回転を教える。
	m_CoinRender.SetRotation(rotation);
}

void Star::Render(RenderContext& rc)
{
	//コインを描画する。
	m_CoinRender.Draw(rc);
}
