//==========================================
// 
// LR間の距離表示処理[LR_length.h]
// Author : Kajino Hiyori _Create2026/07/14~
// 
//==========================================
#ifndef _LR_LENGTH_H_
#define _LR_LENGTH_H_

//=============================
// インクルードファイル
//=============================
#include "main.h"
#include "object.h"

//=============================
// マクロ定義
//=============================
#define LENGTH_DIGIT	(4)	// LR間の距離表示の桁数

//=============================
// 前方宣言
//=============================
class CNumber2D;	// 数字[2D]クラス

//=============================
// LR間の距離表示クラス
//=============================
class CLRLength : public CObject
{
public:
	CLRLength(CObject::PRIORITY priority = CObject::PRIORITY_UI);
	~CLRLength();
	static CLRLength* Create(D3DXVECTOR3 pos, float fLength);
	HRESULT Init(void) { return S_OK; }
	HRESULT Init(D3DXVECTOR3 pos, float fLength);
	void Uninit(void);
	void Update(void);
	void Draw(void);
	void SetPosition(D3DXVECTOR3 pos = INIT_D3DVEC3) {}

private:
	void UpdateTutorial(void);
	void UpdateGame(void);
	void SetTexU(float fLength);
	CNumber2D* m_apNumber[LENGTH_DIGIT];	// 数字表示へのポインタ
	int m_aTecU[LENGTH_DIGIT];	// LR間の距離表示のUV座標を設定
};

#endif // !_PLAYER_H_

#pragma once
