#include "StartGameState.h"
#include "TitleState.h"
#include "GameManager.h"
#include "Dxlib.h"


void StartGameState::Init()
{

	graphs.push_back(GraphDraw("data/haikei.png", 0, 0));		//	背景
	graphs.push_back(GraphDraw("data/Red.png", 410, 280));		//	赤ボタン
	graphs.push_back(GraphDraw("data/Blue.png", 410, 620));		//	青ボタン
	graphs.push_back(GraphDraw("data/Green.png", 1180, 280));	//	緑ボタン
	graphs.push_back(GraphDraw("data/Yellow.png", 1180, 620));	//	黄ボタン
}

void StartGameState::Input()
{
	key.Read();	//	キーの読み込み
}

void StartGameState::Update()
{
	
}

void StartGameState::Draw()
{
	for(const auto& graph : graphs)
	{
		graph.Draw();
	}
}
