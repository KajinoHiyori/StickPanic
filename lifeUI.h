//========================================================
// 
// 体力増減表示処理[lifeUI.h]
// Author : Kajino Hiyori _Create2026/07/21
//
//========================================================
#ifndef _LIFEUI_H_
#define _LIFEUI_H_
//=============================
// インクルードファイル
//=============================
#include "main.h"
#include "object.h"

//=============================
// マクロ定義
//=============================
#define LIFEUISIZE_RATE	(0.15f)		// 体力増減表示の拡大率
#define LIFEUI_WIDTH	(420.0f * LIFEUISIZE_RATE)	// 幅
#define LIFEUI_HEIGHT	(54.0f * LIFEUISIZE_RATE)	// 高さ
#define INLIFEUI_WIDTH	(376.0f * LIFEUISIZE_RATE)	// 体力増減表示内幅
#define INLIFEUI_HEIGHT	(38.0f * LIFEUISIZE_RATE)		// 体力増減表示内縦幅
#define LIFEUI_DIGIT	(2)	// 体力増減UIの桁数

//=============================
// 前方宣言
//=============================
class CPolygon3D;	// ポリゴン3Dクラス
class CNumber3D;	// 数値クラス

//=============================
// 体力増減表示クラス
//=============================
class CLifeUI : public CObject
{
public:
	// 四則演算子
	typedef enum
	{
		TYPE_ADD = 0,	// +
		TYPE_DIS,		// -
		TYPE_MUL,		// ×
		TYPE_DIV,		// ÷
		TYPE_MAX
	}TYPE;

	CLifeUI(CObject::PRIORITY priority = CObject::PRIORITY_UI);
	~CLifeUI();
	static CLifeUI* Create(D3DXVECTOR3 pos, D3DXCOLOR col, TYPE type, int nNum);
	HRESULT Init(void) { return E_FAIL; }
	HRESULT Init(D3DXVECTOR3 pos, D3DXCOLOR col, TYPE type, int nNum);
	void Uninit(void);
	void Update(void);
	void Draw(void);
	void SetPosition(D3DXVECTOR3 pos) {}

private:
	void SetTecU(int nNum);
	D3DXVECTOR3 m_pos;	// 位置
	CPolygon3D* m_pPolygon3D;	// ポリゴン3D情報
	CNumber3D* m_apNumber3D[LIFEUI_DIGIT];	// 数値3D情報
	int m_aNum[LIFEUI_DIGIT];	// 桁ごとの数字保存
	D3DXCOLOR m_col;			// 体力増減表示色
	static const char* m_apFileName[TYPE_MAX];	// テクスチャ名
	D3DXMATRIX m_mtxWorld;	// マトリックス
};

#endif // !_LIFEUI_H_