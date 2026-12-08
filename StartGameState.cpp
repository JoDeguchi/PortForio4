#include "StartGameState.h"
#include "TitleState.h"
#include "GameManager.h"
#include "Dxlib.h"


void StartGameState::Init()
{
	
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
	SetFontSize(60);
	DrawString(300, 300, "ゲーム画面", GetColor(255, 255, 255));
}
