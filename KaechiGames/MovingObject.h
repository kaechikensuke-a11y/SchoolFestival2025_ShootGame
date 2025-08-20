#pragma once

class Player;

class MovingObject : public IGameObject
{
public:
	MovingObject();
	~MovingObject();
	bool Start() override;
	void Update() override;
	void Render(RenderContext& rc) override;

	//ç¿ïWÇê›íËÅB


	void SetPosition(const Vector3& position)
	{
		m_position = position;
	}


	void Move();
	Vector3 m_position;
	Vector3 m_firstPosition;
	ModelRender m_modelRender;
	Player* m_player = nullptr;
	PhysicsStaticObject m_physicsStaticObject;
	CollisionObject* m_collisionObject = nullptr;
	enum enMovingObjectState
	{
		enMovingObjectState_MovingUp,
		enMovingObjectState_MovingDown
	};
	enMovingObjectState m_MovingObjectState = enMovingObjectState_MovingUp;
};

