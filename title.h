//==========================================
// 
// タイトル処理[title.h]
// Author : Kajino Hiyori _Create2026/06/29
// 
//==========================================
#ifndef _TITLE_H_
#define _TITLE_H_

//=============================
// インクルードファイル
//=============================
#include "main.h"
#include "manager.h"

//=============================
// 前方宣言
//=============================
class CMeshField;	// メッシュフィールドクラス
class CMeshWall;	// メッシュウォールクラス
class CLeftPlayer;	// Lplayerクラス
class CRightPlayer;	// Rplayerクラス
class CBasePlayer;	// Bplayerクラス
class CTitleUI;		// タイトルUIクラス
class CQuit;		// APP終了クラス

//=============================
// タイトルクラス
//=============================
class CTitle : public CScene
{
public:
	CTitle(MODE mode);
	~CTitle();
	HRESULT Init(void);
	void Uninit(void);
	void Update(void);
	void Draw(void);
	static CMeshField* GetMeshField(void) { return m_pMeshField; }
	static CMeshWall* GetMeshWall(void) { return m_pMeshWall; }
	static CLeftPlayer* GetLeftPlayer(void) { return m_pLeftPlayer; }
	static CRightPlayer* GetRightPlayer(void) { return m_pRightPlayer; }
	static CBasePlayer* GetBasePlayer(void) { return m_pBasePlayer; }
	static CTitleUI* GetTitleUI(void) { return m_pTitleUI; }
	static CQuit* GetQuit(void) { return m_pQuit; }

private:
	static CMeshField* m_pMeshField;	// メッシュフィールドへのポインタ
	static CMeshWall* m_pMeshWall;		// メッシュウォールへのポインタ
	static CLeftPlayer* m_pLeftPlayer;	// Lplayerへのポインタ
	static CRightPlayer* m_pRightPlayer;	// Rplayerへのポインタ
	static CBasePlayer* m_pBasePlayer;		// Bplayerへのポインタ
	static CTitleUI* m_pTitleUI;			// タイトルUIへのポインタ
	static CQuit* m_pQuit;					// APP終了へのポインタ
};
#endif