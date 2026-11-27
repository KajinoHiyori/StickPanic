//========================================================
// 
// 移動UI処理[moveUI.h]
// Author : Kajino Hiyori _Create2026/09/03
//
//========================================================
#ifndef _MOVE_UI_H_
#define _MOVE_UI_H_
//=============================
// インクルードファイル
//=============================
#include "main.h"
#include "object.h"

//=============================
// マクロ定義
//=============================
#define MOVEUI_POS_Y		(6.0f)	// 高度変更

//=============================
// 前方宣言
//=============================
class CPolygonField;	// ポリゴン3Dクラス

//=============================
// 移動クラス
//=============================
class CMoveUI : public CObject
{
public:
	// テクスチャ種類
	typedef enum
	{
		TEXTURE_NONE = -1,		// 初期化
		TEXTURE_BG,				// 背景
		TEXTURE_LSTICKBG,		// Lスティック背景
		TEXTURE_LSTICK,			// Lスティック
		TEXTURE_RSTICKBG,		// Rスティック背景
		TEXTURE_RSTICK,			// Rスティック
		TEXTURE_W,				// W
		TEXTURE_A,				// A
		TEXTURE_S,				// S
		TEXTURE_D,				// D
		TEXTURE_I,				// I
		TEXTURE_J,				// J
		TEXTURE_K,				// K
		TEXTURE_L,				// L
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
		TEXTYPE_STICKBG,	// スティック背景
		TEXTYPE_STICK,		// スティック
		TEXTYPE_UP,			// 上
		TEXTYPE_DOWN,		// 下
		TEXTYPE_LEFT,		// 左
		TEXTYPE_RIGHT,		// 右
		TEXTYPE_MAX
	}TEXTYPE;

	CMoveUI(CObject::PRIORITY priority = CObject::PRIORITY_UI);
	~CMoveUI();
	static CMoveUI* Create(TYPE type, D3DXVECTOR3 pos);
	HRESULT Init(void) { return S_OK; }
	HRESULT Init(TYPE type, D3DXVECTOR3 pos);
	void Uninit(void);
	void Update(void);
	void Draw(void);
	void SetPosition(D3DXVECTOR3 pos) { m_Pos = pos; m_Pos.y += MOVEUI_POS_Y; }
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