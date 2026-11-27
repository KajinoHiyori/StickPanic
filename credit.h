//==========================================
// 
// クレジット処理[credit.h]
// Author : Kajino Hiyori _Create2026/08/21
// 
//==========================================
#ifndef _CREDIT_H_
#define _CREDIT_H_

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
class CCreditUI;		// クレジットUIクラス

//=============================
// クレジットクラス
//=============================
class CCredit : public CScene
{
public:
	CCredit(MODE mode);
	~CCredit();
	HRESULT Init(void);
	void Uninit(void);
	void Update(void);
	void Draw(void);
	static CMeshField* GetMeshField(void) { return m_pMeshField; }
	static CMeshWall* GetMeshWall(void) { return m_pMeshWall; }
	static CLeftPlayer* GetLeftPlayer(void) { return m_pLeftPlayer; }
	static CRightPlayer* GetRightPlayer(void) { return m_pRightPlayer; }
	static CBasePlayer* GetBasePlayer(void) { return m_pBasePlayer; }
	static CCreditUI* GetCreditUI(void) { return m_pCreditUI; }

private:
	static CMeshField* m_pMeshField;	// メッシュフィールドへのポインタ
	static CMeshWall* m_pMeshWall;		// メッシュウォールへのポインタ
	static CLeftPlayer* m_pLeftPlayer;	// Lplayerへのポインタ
	static CRightPlayer* m_pRightPlayer;	// Rplayerへのポインタ
	static CBasePlayer* m_pBasePlayer;		// Bplayerへのポインタ
	static CCreditUI* m_pCreditUI;			// クレジットUIへのポインタ
};
#endif