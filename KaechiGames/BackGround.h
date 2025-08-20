#pragma once
class BackGround : public IGameObject
{
public:
	BackGround();
	~BackGround();

	//ï`âÊä÷êî
	void Render(RenderContext& rc);

	//ÉÇÉfÉãÉåÉìÉ_Å[
	ModelRender m_modelRender;
	ModelRender m_House;
	ModelRender m_modan;
	ModelRender m_Tower;
	ModelRender m_Home;
	ModelRender m_RedHome;


	PhysicsStaticObject physicsStaticObject;
	PhysicsStaticObject modanPhysicsStaticObject;
	PhysicsStaticObject HousePhysicsStaticObject;
	PhysicsStaticObject TowerPhysicsStaticObject;
	PhysicsStaticObject HomePhysicsStaticObject;
	PhysicsStaticObject RedHomePhysicsStaticObject;


};

