//========================================================
// 
// ゲージ処理[gauge.h]
// Author : Kajino Hiyori _Create2026/07/09
//
//========================================================
#ifndef _GAUGE_H_
#define _GAUGE_H_
//=============================
// インクルードファイル
//=============================
#include "main.h"

//=============================
// マクロ定義
//=============================
#define GAUGESIZE_RATE	(0.15f)		// ゲージの拡大率
#define GAUGE_WIDTH		(420.0f * GAUGESIZE_RATE)	// 幅
#define GAUGE_HEIGHT	(54.0f * GAUGESIZE_RATE)	// 高さ
#define INGAUGE_WIDTH	(376.0f * GAUGESIZE_RATE)	// ゲージ内幅
#define INGAUGE_HEIGHT	(38.0f * GAUGESIZE_RATE)		// ゲージ内縦幅

//=============================
// 前方宣言
//=============================
class CPolygon3D;	// ポリゴン3Dクラス

//=============================
// ゲージクラス
//=============================
class CGauge
{
public:
	// ゲージのテクスチャ
	typedef enum
	{
		TYPE_BG = 0,	// 背景
		TYPE_GAUGE,		// ゲージ
		TYPE_FRAME,		// フレーム
		TYPE_MAX
	}TYPE;

	CGauge();
	~CGauge();
	static CGauge* Create(D3DXVECTOR3 pos, int nMaxGauge, float fResidue, D3DXCOLOR col);
	HRESULT Init(D3DXVECTOR3 pos, int nMaxGauge, float fResidue, D3DXCOLOR col);
	void Uninit(void);
	void Update(float fResidue, D3DXVECTOR3 pos);
	void Draw(void);

private:
	D3DXVECTOR3 m_pos;	// 位置
	CPolygon3D* m_aPolygon3D[TYPE_MAX];	// ポリゴン3D情報
	int m_nMaxGauge;	// ゲージ最大値
	D3DXCOLOR m_col;	// ゲージ色
	static const char* m_apFileName[TYPE_MAX];	// テクスチャ名
	D3DXMATRIX m_mtxWorld;	// マトリックス
};

#endif // !_GAUGE_H_