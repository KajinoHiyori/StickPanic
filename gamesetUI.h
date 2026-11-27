//========================================================
// 
// ゲームセットUI処理[gamesetUI.h]
// Author : Kajino Hiyori _Create2026/08/04
//
//========================================================
#ifndef _GAMEESET_UI_H_
#define _GAMEESET_UI_H_
//=============================
// インクルードファイル
//=============================
#include "main.h"
#include "object.h"

//=============================
// 前方宣言
//=============================
class CPolygon2D;	// ポリゴン2Dクラス

//=============================
// ゲームセットUIクラス
//=============================
class CGameSetUI : public CObject
{
public:
	// UIの種類
	typedef enum
	{
		TYPE_GAMESET = 0,	// ゲームセット
		TYPE_MAX
	}TYPE;

	CGameSetUI(CObject::PRIORITY priority = CObject::PRIORITY_UI);
	~CGameSetUI();
	static CGameSetUI* Create(void);
	HRESULT Init(void);
	void Uninit(void);
	void Update(void);
	void Draw(void);
	void SetPosition(D3DXVECTOR3 pos) {}

private:
	void UpdateGame(void);
	CPolygon2D* m_apPolygon[TYPE_MAX];	// ポリゴン情報
	static const char* m_apFileName[TYPE_MAX];	// 共有テクスチャ名
	bool m_bDisp;	// 表示切り替え管理
};

#endif // !_GAME_UI_H_

