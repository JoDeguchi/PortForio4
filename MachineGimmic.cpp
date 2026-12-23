#include "MachineGimmic.h"

void MachineGimmic::Init()
{

}

void MachineGimmic::Update()
{
	if (CheckHitKey(KEY_INPUT_F1))
	{
		HitApper = true;
	}
}

void MachineGimmic::Draw() const
{
	if (HitApper)
	{
		SetDrawBlendMode(DX_BLENDMODE_ALPHA, 90);
		//	１個目
		DrawFillBox(200, 100, 500, 300, GetColor(0, 255, 255));
		//	２個目
		DrawFillBox(570, 100, 800, 300, GetColor(0, 255, 255));
		//	3個目
		DrawFillBox(1300, 100, 1500, 300, GetColor(0, 255, 255));
		SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
	}
	
}