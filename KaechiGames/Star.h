#pragma once
#include "sound/SoundSource.h"
class Player;
class Game;
class Star : public IGameObject
{
public:
	Star();
	~Star();
	bool Start()override;
	void Update();
	void Render(RenderContext& renderContext);
	void Move();
	void Rotation();
	ModelRender m_CoinRender;
	//ç¿ïW
	Vector3 position;
	Quaternion rotation;
	Player* player;
	Vector3 firstPosition;
	SoundSource* StarBGM;
	Game* m_game;
};

