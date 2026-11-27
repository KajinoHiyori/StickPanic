//==========================================
// 
// APP終了処理[quit.h]
// Author : Kajino Hiyori _Create2026/08/24~
// 
//==========================================
#ifndef _QUIT_H_
#define _QUIT_H_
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
// APP終了クラス
//=============================
class CQuit : public CObject
{
public:
	typedef enum
	{
		MENU_YES = 0,	// yes
		MENU_NO,		// no
		MENU_QUIT,		// quit
		MENU_MAX
	}MENU;

	typedef enum
	{
		TYPE_ALLBG = 0,	// 背景を暗くする
		TYPE_ESCBG,		// 赤バツの背景
		TYPE_ESCCROSS,	// 赤バツ
		TYPE_BG,		// 背景
		TYPE_YES,		// YES
		TYPE_NO,		// NO
		TYPE_MAX
	}TYPE;

	CQuit(CObject::PRIORITY priority = PRIORITY_PAUSE);
	~CQuit();
	static CQuit* Create(void);
	HRESULT Init(void);
	void Uninit(void);
	void Update(void);
	void Draw(void);
	bool GetQuitState(void) { return m_bQuit; }
	void SetQuitState(bool bPause) { m_bQuit = bPause; }
	void SetPosition(D3DXVECTOR3 pos) {}

private:
	void MouseSelect(void);
	void NormalSelect(void);
	void SetModeColor(void);
	void DecisionMenu(void);
	MENU m_menu;	// 現在選択されているメニュー
	bool m_bQuit;	// ポーズ状態[true : 終了選択中 / false : 終了選択中でない]
	bool m_bDisp;	// 表示状態
	int m_nFrame;	// 連続処理を防止
	D3DXVECTOR3 m_mousePos;	// マウス位置
	D3DXVECTOR3 m_mousePosOld;	// 過去のマウス位置
	CPolygon2D* m_apPolygon[CQuit::TYPE_MAX];	// ポリゴン情報[object継承無]
	static const char* m_apFilename[CQuit::TYPE_MAX];	// テクスチャファイル名
};
#endif // !_PAUSE_H_