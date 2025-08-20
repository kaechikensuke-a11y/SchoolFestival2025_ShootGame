#include "stdafx.h"
#include "Player.h"
#include "sound/SoundEngine.h"

Player::Player()
{
	//アニメーションクリップをロードする。
	animationClips[enAnimationClip_Idle].Load("Assets/animData/iDle.tka");
	animationClips[enAnimationClip_Idle].SetLoopFlag(true);
	animationClips[enAnimationClip_Walk].Load("Assets/animData/Walk.tka");
	animationClips[enAnimationClip_Walk].SetLoopFlag(true);
	animationClips[enAnimationClip_Jump].Load("Assets/animData/Jump.tka");
	animationClips[enAnimationClip_Jump].SetLoopFlag(false);
	animationClips[enAnimationClip_Run].Load("Assets/animData/Run.tka");
	animationClips[enAnimationClip_Run].SetLoopFlag(true);
	
	//ユニティちゃんのモデルを読み込む。
	m_modelRender.Init("Assets/modelData/unityChan.tkm", animationClips, enAnimationClip_Num, enModelUpAxisY);
		
	//キャラコンを初期化する。
	characterController.Init(25.0f, 75.0f, m_position);

}

Player::~Player()
{

}

//更新処理。
void Player::Update()
{
	//移動処理。
	Move();

	//回転処理。
	Rotation();

	//ステート処理。
	ManageState();

	//アニメーションの再生。
	PlayAnimation();

	//絵描きさんの更新処理。
	m_modelRender.Update();


}

void Player::Move()
{
	//xzの移動速度を0.0fにする。
	moveSpeed.x = 0.0f;
	moveSpeed.z = 0.0f;

	//左スティックの入力量を取得。
	Vector3 stickL;
	stickL.x = g_pad[0]->GetLStickXF();
	stickL.y = g_pad[0]->GetLStickYF();

	//カメラの前方向と右方向のベクトルを持ってくる。
	Vector3 forward = g_camera3D->GetForward();
	Vector3 right = g_camera3D->GetRight();
	//y方向に移動させない。
	forward.y = 0.0f;
	right.y = 0.0f;

	float SpeedPower = 330.0f;

	//地面に付いていたら。
	if (characterController.IsOnGround() == true)
	{
		//重力を無くす。
		moveSpeed.y = 0.0f;
	}

	if (characterController.IsOnGround())
	{
		//重力を無くす。
		moveSpeed.y = 0.0f;
		jumpCount = 0;
	}
	float deltaTime = 1.0f / 60.0f;

	isRunning = g_pad[0]->IsPress(enButtonY) && canRun;
	// Bボタンが押されていてスタミナがあるなら走る


	if (isRunning)
	{
		SpeedPower = 660.0f;
		

		stamina -= staminaConsumeRate * deltaTime;
		if (stamina <= 0.0f)
		{
			stamina = 0.0f;
			canRun = false;   // スタミナが尽きたら走れなくする
		}
	}
	else
	{
		SpeedPower = 330.0f;
		// 止まっていたら回復
		stamina += staminaRecoveryRate * deltaTime;
		if (stamina >= maxStamina)
		{
			stamina = maxStamina;
			canRun = true;   // 少し回復したらまた走れる
		}
	}
		//左スティックの入力量と120.0fを乗算
		right *= stickL.x * SpeedPower;
		forward *= stickL.y * SpeedPower;


		//Aボタンが押されたら。
		if (g_pad[0]->IsTrigger(enButtonA))
		{


			g_soundEngine->ResistWaveFileBank(0, "Assets/sound/Jump.wav");
			//BGMの再生
			JumpBGM = NewGO<SoundSource>(0);
			JumpBGM->Init(0);
			JumpBGM->Play(false);

			if (jumpCount < 2)
			{
				moveSpeed.y = 700.0f;


				jumpCount++;
			}


		}

		//地面に付いていなかったら。
		else
		{
			//重力を発生させる。
			moveSpeed.y -= 25.5f;
		}


		//ステージ外に落下したらファーストポジションに戻る
		if (m_position.y < -10.0f)
		{
			g_soundEngine->ResistWaveFileBank(4, "Assets/sound/Fall.wav");
			//BGMの再生
			FallBGM = NewGO<SoundSource>(4);
			FallBGM->Init(4);
			FallBGM->Play(false);

			m_position = { 0.0f,5.0f,0.0f };
			moveSpeed = Vector3::Zero;
			characterController.SetPosition(m_position);
		}



		//移動速度にスティックの入力量を加算する。
		moveSpeed += right + forward;

		//キャラクターコントローラーを使って座標を移動させる。
		m_position = characterController.Execute(moveSpeed, 1.0f / 60.0f);
		//絵描きさんに座標を教える。
		m_modelRender.SetPosition(m_position);
	
}

	void Player::Rotation()
	{
		//xかzの移動速度があったら（スティック入力があったら）。
		if (fabsf(moveSpeed.x) >= 0.001f or fabsf(moveSpeed.z) >= 0.001f)
		{
			//キャラクターの方向を変える。
			rotation.SetRotationYFromDirectionXZ(moveSpeed);
			//絵描きさんに回転を教える。
			m_modelRender.SetRotation(rotation);
		}
	}


//ステート管理。
void Player::ManageState()
{
	//地面に付いていなかったら。
	if (characterController.IsOnGround() == false)
	{
		//ステートを１（ジャンプ中）にする。
		playerState = 1;
		//ここでManageStateの処理を終わらせる。
		return;
	}
	//地面に付いていたら。
	//xかzの移動速度があったら（スティックの入力があったら）。
	if (fabsf(moveSpeed.x) >= 0.001f or fabsf(moveSpeed.z) >= 0.001f)
	{
		//ステートを2(歩き)にする。
		playerState = 2;
		
		if (g_pad[0]->IsPress(enButtonY))
		{
			playerState = 3;
		}
	}

	if (fabsf(moveSpeed.x) >= 0.001f || fabsf(moveSpeed.z) >= 0.001f)
	{
		playerState = isRunning && canRun ? 3 : 2;
	}

	
	
	//xとzの移動速度が無かったら（スティックの入力がなかったら）。
	else
	{
		//ステートを0(待機)にする。
		playerState = 0;
	}
}
void Player::PlayAnimation()
{
	//Switch文
	switch (playerState) {
		//プレイヤーステートが0(待機)だったら。
	case 0:
		//待機アニメーションを再生する。
		m_modelRender.PlayAnimation(enAnimationClip_Idle);
		break;
		//プレイヤーステートが１(ジャンプ中)だったら。
	case 1:
		//ジャンプアニメーションを再生する。
		m_modelRender.PlayAnimation(enAnimationClip_Jump);
		break;
	case 2:
		//歩きアニメーションを再生する。
		m_modelRender.PlayAnimation(enAnimationClip_Walk);
		break;
	case 3:
		m_modelRender.PlayAnimation(enAnimationClip_Run);
		break;
	}
}

//描画処理。
void Player::Render(RenderContext& rc)
{
	//ユニティちゃんを描画する。
	m_modelRender.Draw(rc);
}