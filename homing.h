//========================================================
// 
// ホーミング処理[homing.h]
// Author : Kajino Hiyori _Create2026/07/09
//
//========================================================
#ifndef _HOMING_H_
#define _HOMING_H_
//=============================
// インクルードファイル
//=============================
#include "main.h"

//=============================
// マクロ定義
//=============================

//=============================
// 前方宣言
//=============================
class CPolygon3D;	// ポリゴン3Dクラス

//=============================
// ホーミングクラス
//=============================
class CHoming
{
public:
	CHoming();
	~CHoming();
	static CHoming* Create(D3DXVECTOR3 pos, D3DXCOLOR col);
	HRESULT Init(D3DXVECTOR3 pos, D3DXCOLOR col);
	void Uninit(void);
	void Update(D3DXVECTOR3 pos);
	void Draw(void);

private:
	D3DXVECTOR3 m_pos;	// 位置
	CPolygon3D* m_pPolygon3D;	// ポリゴン3D情報
	D3DXCOLOR m_col;	// ホーミング色
	static const char* m_pFileName;	// テクスチャ名
	D3DXMATRIX m_mtxWorld;	// マトリックス
};

#endif // !_HOMING_H_