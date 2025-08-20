#pragma once
#include "sound/SoundSource.h"
#include "Level3DRender/LevelRender.h"
class Player;
class BackGround;
class GameCamera;
class MovingObject;
class Star;
//Gameシーンを管理するクラス。
class Game : public IGameObject
{
public:
	Game();
	~Game();

	bool Start();

	//更新処理。
	void Update();
	void Render(RenderContext& rc);

	//星をまとめる
	void MakeStar(const Vector3& pos);

	//空の実装
	void InitSky();

	SoundSource* GameBGM;

	Player* m_player;  //プレイヤー
	GameCamera* m_gameCamera;  //ゲームカメラ。
	BackGround* m_ground;
	MovingObject* m_movingObject;
	ModelRender m_background;
	PhysicsStaticObject m_physicsStaticObject;
	FontRender m_tgbRender;
	FontRender m_yhnRender;
	std::vector<Star* > stars;

	int popStarCount = 0;
	int restStarCount = 0;

	float m_timer = 180.0f;  //タイマー
	


	SkyCube* m_skyCube = nullptr; //スカイキューブ　（空の実装）
	int m_skyCubeType = enSkyCubeType_Day;
	


};

