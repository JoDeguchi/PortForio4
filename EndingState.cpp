#include "EndingState.h"
#include "TitleState.h"
#include "GameManager.h"
#include "Dxlib.h"


void EndingState::Init()
{
	
}

void EndingState::Input()
{
	key.Read();	//	キーの読み込み

	//	エンターキーでゲーム画面へ
	if (key.CheckReleaseKey(KEY_INPUT_RETURN)) {

		manager->ChangeState(
			std::make_unique<TitleState>(manager)
		);
	}
}

void EndingState::Update()
{

}

void EndingState::Draw()
{
	DrawFillBox(0, 0, 1700, 1000, GetColor(6, 12, 26));
	SetFontSize(64);
	DrawString(1700 / 2, 360,
		"脱出成功", GetColor(120, 240, 255));

	SetFontSize(30);
	DrawString(1700 / 2, 480, 
		"扉の向こうは、まだ研究所の通路だった。", GetColor(220, 235, 250));

	DrawString(1700 / 2, 620,
		"Enterでタイトルへ", GetColor(220, 235, 250));
}
