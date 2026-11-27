//========================================================
// 
// モードセレクトUI処理[modeselectUI.h]
// Author : Kajino Hiyori _Create2026/09/03
//
//========================================================
#ifndef _MODESELECT_UI_H_
#define _MODESELECT_UI_H_
//=============================
// インクルードファイル
//=============================
#include "main.h"
#include "object.h"

//=============================
// マクロ定義
//=============================

//=============================
// 前方宣言
//=============================
class CPolygonField;	// ポリゴン3Dクラス
class CLeftPlayer;	// Lplayerクラス
class CRightPlayer;	// Rplayerクラス
class CBasePlayer;	// Bplayerクラス

//=============================
// モードセレクトクラス
//=============================
class CModeSelectUI : public CObject
{
public:
	// テクスチャ種類
	typedef enum
	{
		TEXTURE_NONE = -1,		// 初期化
		TEXTURE_BG,				// ゲーム開始背景
		TEXTURE_GAME_FRAME,		// ゲーム開始フレーム
		TEXTURE_TITLE_FRAME,	// タイトルに戻るフレーム
		TEXTURE_ICONL,			// アイコンL
		TEXTURE_ICONR,			// アイコンR
		TEXTURE_ICONB,			// アイコンB
		TEXTURE_MAX
	}TEXTURE;

	// 自身の種類管理
	typedef enum
	{
		TYPE_NONE = -1,
		TYPE_GAME,	// ゲーム開始
		TYPE_TITLE,	// タイトルに戻る
		TYPE_MAX
	}TYPE;

	// テクスチャの種類を格納
	typedef enum
	{
		TEXTYPE_BG = 0,	// 背景
		TEXTYPE_FRAME,	// フレーム
		TEXTYPE_ICON_L,	// アイコンL
		TEXTYPE_ICON_R,	// アイコンR
		TEXTYPE_ICON_B,	// アイコンB
		TEXTYPE_MAX
	}TEXTYPE;

	CModeSelectUI(CObject::PRIORITY priority = CObject::PRIORITY_UI);
	~CModeSelectUI();
	static CModeSelectUI* Create(TYPE type, D3DXVECTOR3 pos);
	HRESULT Init(void) { return S_OK; }
	HRESULT Init(TYPE type, D3DXVECTOR3 pos);
	void Uninit(void);
	void Update(void);
	void Draw(void);
	void SetPosition(D3DXVECTOR3 pos) {}

private:
	bool Collison(CLeftPlayer* pLeftPlayer, CRightPlayer* pRightPlayer, CBasePlayer* pBasePlayer);
	void UpdateBG(void);
	CPolygonField* m_apPolygon[TEXTYPE_MAX];	// ポリゴン情報
	D3DXVECTOR3 m_Pos;		// 位置情報
	D3DXVECTOR3 m_Rot;		// 位置情報
	TYPE m_type;	// 種類
	int m_nCounter;	// 選択管理カウンター
	bool m_abDisp[TEXTYPE_MAX];	// 表示管理
	bool m_bCollisionOld;	// 過去の判定を取得
	static const char* m_apFileName[TEXTURE_MAX];	// テクスチャ名
};
#endif // !_MODESELECT_UI_H_