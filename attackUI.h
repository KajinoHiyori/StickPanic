//========================================================
// 
// 攻撃UI処理[attackUI.h]
// Author : Kajino Hiyori _Create2026/09/03
//
//========================================================
#ifndef _ATTACK_UI_H_
#define _ATTACK_UI_H_
//=============================
// インクルードファイル
//=============================
#include "main.h"
#include "object.h"

//=============================
// マクロ定義
//=============================
#define ATTACKUI_POS_Y		(6.0f)	// 高度変更

//=============================
// 前方宣言
//=============================
class CPolygonField;	// ポリゴン3Dクラス

//=============================
// 攻撃クラス
//=============================
class CAttackUI : public CObject
{
public:
	// テクスチャ種類
	typedef enum
	{
		TEXTURE_NONE = -1,	// 初期化
		TEXTURE_BG,			// 背景
		TEXTURE_LSHIFT,		// Lshift
		TEXTURE_LB,			// LB/LT
		TEXTURE_RSHIFT,		// Rshift
		TEXTURE_RB,			// RB/RT
		TEXTURE_MAX
	}TEXTURE;

	// 自身の種類管理
	typedef enum
	{
		TYPE_NONE = -1,
		TYPE_LEFT,	// 左
		TYPE_RIGHT,	// 右
		TYPE_MAX
	}TYPE;

	// テクスチャの種類を格納
	typedef enum
	{
		TEXTYPE_BG = 0,		// 背景
		TEXTYPE_SHITF,		// keyboard
		TEXTYPE_TRIGGER,	// joypad
		TEXTYPE_MAX
	}TEXTYPE;

	CAttackUI(CObject::PRIORITY priority = CObject::PRIORITY_UI);
	~CAttackUI();
	static CAttackUI* Create(TYPE type, D3DXVECTOR3 pos);
	HRESULT Init(void) { return S_OK; }
	HRESULT Init(TYPE type, D3DXVECTOR3 pos);
	void Uninit(void);
	void Update(void);
	void Draw(void);
	void SetPosition(D3DXVECTOR3 pos) { m_Pos = pos; m_Pos.y += ATTACKUI_POS_Y; }
	void SetRotation(D3DXVECTOR3 rot) { m_Rot = rot; }

private:
	CPolygonField* m_apPolygon[TEXTYPE_MAX];	// ポリゴン情報
	D3DXVECTOR3 m_Pos;		// 位置情報
	D3DXVECTOR3 m_Rot;		// 位置情報
	D3DXCOLOR m_col;		// 色情報
	TYPE m_type;	// 種類
	static const char* m_apFileName[TEXTURE_MAX];	// テクスチャ名
};
#endif // !_MODESELECT_UI_H_