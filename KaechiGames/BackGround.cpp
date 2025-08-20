#include "stdafx.h"
#include "BackGround.h"

BackGround::BackGround()
{
	//床の生成
	m_modelRender.Init("Assets/modelData/street2.tkm");
	m_modelRender.SetPosition(-720.0f, 0.0f, 0.0f);
	m_modelRender.Update();
	physicsStaticObject.CreateFromModel(m_modelRender.GetModel(),m_modelRender.GetModel().GetWorldMatrix());
	//モダンハウス１
	m_House.Init("Assets/modelData/modan1.tkm");
	m_House.SetPosition({ 400.0f,0.0f,200.0f });
	m_House.Update();
	modanPhysicsStaticObject.CreateFromModel(m_House.GetModel(), m_House.GetModel().GetWorldMatrix());
	//モダンハウス２
	m_modan.Init("Assets/modelData/modan3.tkm");
	m_modan.SetPosition({ -1500.0f,0.0f,300.0f });
	m_modan.Update();
	HousePhysicsStaticObject.CreateFromModel(m_modan.GetModel(), m_modan.GetModel().GetWorldMatrix());
	//モダンハウス３
	m_Home.Init("Assets/modelData/House.tkm");
	m_Home.SetPosition({ -1500.0f,0.0f,-750.0f });
	m_Home.Update();
	HomePhysicsStaticObject.CreateFromModel(m_Home.GetModel(), m_Home.GetModel().GetWorldMatrix());
	//モダンハウス４
	m_RedHome.Init("Assets/modelData/modan4.tkm");
	m_RedHome.SetPosition({ 400.0f,0.0f,-600.0f });
	m_RedHome.Update();
	RedHomePhysicsStaticObject.CreateFromModel(m_RedHome.GetModel(), m_RedHome.GetModel().GetWorldMatrix());
	//ビル
	m_Tower.Init("Assets/modelData/Tower.tkm");
	m_Tower.SetPosition({ -471.0f,0.0f,1030.0f });
	m_Tower.Update();
	TowerPhysicsStaticObject.CreateFromModel(m_Tower.GetModel(), m_Tower.GetModel(). GetWorldMatrix());


	//当たり判定の可視化
	//wPhysicsWorld::GetInstance()->EnableDrawDebugWireFrame();
}

BackGround::~BackGround()
{

}

void BackGround::Render(RenderContext& rc)
{
	//モデルを描画する。
	m_modelRender.Draw(rc);
	m_House.Draw(rc);
	m_modan.Draw(rc);
	m_Tower.Draw(rc);
	m_Home.Draw(rc);
	m_RedHome.Draw(rc);
}
