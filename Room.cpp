#include "Dxlib.h"
#include "Room.h"

void Room::Init()
{
	bg = GraphDraw("data/haikei.png", 0, 0);
}

void Room::Update()
{
	if (CheckHitKey(KEY_INPUT_F1))
	{
		HitApper = true;
	}
}

void Room::Draw()
{
	bg.Draw();

	//	プレイヤーの移動制限を四角形で描画
	if (HitApper)
	{
		SetDrawBlendMode(DX_BLENDMODE_ALPHA, 90);
		DrawFillBox(120, 250, 1550, 770, GetColor(255, 255, 0));
		SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
	}
	


}