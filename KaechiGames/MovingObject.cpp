#include "stdafx.h"
#include "MovingObject.h"
#include "Player.h"

namespace
{
	Vector3 SCALE = Vector3(1.5f, 1.5f, 1.5f);
	float SPEED = 100.0f;
	float LIMITED = 300.0f;
	Vector3 COLLISION_HEIGHT = Vector3(0.0f, 50.0f, 0.0f);
	Vector3 COLLISION_SIZE = Vector3(365.0f, 5.0f, 225.0f);
}

MovingObject::MovingObject()
{

}

MovingObject::~MovingObject()
{

}

bool MovingObject::Start()
{
	m_modelRender.Init("Assets/modelData/MoveObject.tkm");
	m_modelRender.SetScale(SCALE);
	m_modelRender.Update();
	m_physicsStaticObject.CreateFromModel(m_modelRender.GetModel(), m_modelRender.GetModel(). GetWorldMatrix());

	m_collisionObject = NewGO<CollisionObject>(0,"collisionObject");

	m_collisionObject->CreateBox(
		m_position + COLLISION_HEIGHT,
		Quaternion::Identity,
		COLLISION_SIZE
	);
	m_collisionObject->SetIsEnableAutoDelete(false);
	m_firstPosition = m_position;

	m_player = FindGO<Player>("player");
	return true;
}



void MovingObject::Update()
{
	if (m_player == nullptr)
	{
		m_player = FindGO<Player>("player");
		return;
	}

	Move();

	m_modelRender.Update();

	m_physicsStaticObject.SetPosition(m_position);
	m_collisionObject->SetPosition(m_position + COLLISION_HEIGHT);
}

void MovingObject::Move()
{

	Vector3 moveSpeed = Vector3::Zero;

	if (m_MovingObjectState == enMovingObjectState_MovingUp)
	{
		moveSpeed.y= -SPEED;
	}
	else if (m_MovingObjectState == enMovingObjectState_MovingDown)
	{
		moveSpeed.y = SPEED;
	}

	m_position += moveSpeed * g_gameTime->GetFrameDeltaTime();

	if (m_MovingObjectState == enMovingObjectState_MovingUp)
	{
		if (m_firstPosition.y - LIMITED >= m_position.y)
		{
			m_MovingObjectState = enMovingObjectState_MovingDown;
		}
	}
	else if (m_MovingObjectState == enMovingObjectState_MovingDown)
	{
		if (m_firstPosition.y + LIMITED <= m_position.y)
		{
			m_MovingObjectState = enMovingObjectState_MovingUp;
		}
	}


	m_modelRender.SetPosition(m_position);

	//コリジョンオブジェクトとプレイヤーのキャラクターコントローラーが。
	//衝突したら。(キャラクターが動く床の上に乗ったら)。
	
}

void MovingObject::Render(RenderContext& rc)
{
	m_modelRender.Draw(rc);
}
