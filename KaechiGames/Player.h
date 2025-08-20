#pragma once
#include "sound/SoundSource.h"
class Player : public IGameObject
{
public:
	Player();
	~Player();
	//更新処理
	void Update();
	//描画距離。
	void Render(RenderContext& rc);
	//移動処理。
	void Move();
	//回転処理。
	void Rotation();
	//ステート管理。
	void ManageState();
	//アニメーションの再生。
	void PlayAnimation();
	//タイトルのBGM
	SoundSource* JumpBGM;
	SoundSource* FallBGM;

	Vector3 GetPosition() const
	{
		return m_position;
	}

	//メンバ変数。
	ModelRender m_modelRender; //モデルレンダー。
	Vector3 m_position; //座標。

	enum EnAnimationClip 
	{
		//アニメーション
	enAnimationClip_Idle,
	enAnimationClip_Walk,
	enAnimationClip_Jump,
	enAnimationClip_Run,
	enAnimationClip_Num,
	};
	//アニメーションクリップ
	AnimationClip animationClips[enAnimationClip_Num];
	//キャラクターコントローラー。
	CharacterController characterController;
	//移動速度。
	Vector3 moveSpeed;
	//クォータニオン。
	Quaternion rotation;

	//プレイヤーのステート状態を表す。
	int playerState = 0;

	int getStarCount = 0;

	int jumpCount = 0;

	float stamina = 100.0f;
	const float maxStamina = 100.0f;
	const float staminaRecoveryRate = 20.0f;   // 毎秒回復量
	const float staminaConsumeRate = 30.0f;    // 毎秒消費量
	bool canRun = true;                        // スタミナがあるかどうか
	bool isRunning = false;                    // 実際に走ってるか
};

