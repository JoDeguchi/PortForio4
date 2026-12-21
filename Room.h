#pragma once
#include "Graph.h"

//	背景（マップ）の処理
class Room
{
private:

	GraphDraw bg;	//	背景画像用インスタンス
	bool  HitApper = false;

public:

	void Init();
	void Draw();

	void Update();

};
