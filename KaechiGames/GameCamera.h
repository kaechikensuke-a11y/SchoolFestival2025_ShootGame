#pragma once

class Player;

//ゲーム中のカメラを制御する。
class GameCamera : public IGameObject
{
public:
	GameCamera();
	~GameCamera();
	bool Start();
	void Update();
	//メンバ変数。
	Player* m_player; //プレイヤー
	//注視点から視点に向かうベクトル。
	Vector3 m_toCameraPos;
	
};

