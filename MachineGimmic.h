#pragma once
#include "Dxlib.h"

/// <summary>
/// マップの壁にある機械類のギミック
/// </summary>
class MachineGimmic
{
private:
	bool  HitApper = false;
public:

	void Init();
	void Update();
	void Draw() const;

};