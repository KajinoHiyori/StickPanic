//========================================================
// 
// タイトルUI処理[titleUI.h]
// Author : Kajino Hiyori _Create2026/08/04
//
//========================================================
#ifndef _TITLE_UI_H_
#define _TITLE_UI_H_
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
// タイトルUIクラス
//=============================
class CTitleUI : public CObject
{
public:
	// UIの種類
	typedef enum
	{
		TYPE_LOGO = 0,	// ロゴ
		TYPE_GAMESTART,	// GAME START
		TYPE_TUTORIAL,	// TUTORIAL
		TYPE_RANKING,	// RANKING
		TYPE_CREDITS,	// CREDITS
		TYPE_QUITGAME,	// QUIT GAME
		TYPE_MAX
	}TYPE;

	CTitleUI(CObject::PRIORITY priority = CObject::PRIORITY_UI);
	~CTitleUI();
	static CTitleUI* Create(void);
	HRESULT Init(void);
	void Uninit(void);
	void Update(void);
	void Draw(void);
	void SetPosition(D3DXVECTOR3 pos) {}

private:
	void UpdateTitle(void);
	void MouseSelect(void);
	void StickSelect(void);
	void NormalSelecl(void);
	CPolygon2D* m_apPolygon[TYPE_MAX];	// ポリゴン情報
	static const char* m_apFileName[TYPE_MAX];	// 共有テクスチャ名
	int m_nSelect;	// 選択状態
	D3DXVECTOR3 m_mousePos;	// マウスの現在位置
	D3DXVECTOR3 m_mousePosOld;	// マウスの過去の位置
	bool m_bSelectMouse;	// マウスクリックによる選択判定
	bool m_bSwichMotion;	// モーション切り替え管理
};

#endif // !_GAME_UI_H_

