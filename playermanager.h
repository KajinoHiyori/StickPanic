//========================================================
// 
// player管理処理[baseplayer.h]
// Author : Kajino Hiyori _Create2026/09/23
//
//========================================================
#ifndef _PLAYER_MANAGER_H_
#define _PLAYER_MANAGER_H_
//=============================
// インクルードファイル
//=============================
#include "main.h"
#include "object.h"
#include "leftplayer.h"
#include "rightplayer.h"
#include "baseplayer.h"
#include "triangle.h"

//=============================
// プレイヤー管理クラス
//=============================
class CPlayerManager : public CObject
{
public:
	CPlayerManager(CObject::PRIORITY priority = CObject::PRIORITY_CHARACTOR);
	~CPlayerManager();
	static CPlayerManager* Create(void);
	HRESULT Init(void);
	void Uninit(void);
	void Update(void);
	void Draw(void);
	void SetPosition(D3DXVECTOR3 pos) {}

private:
	void UpdateTutorial(CLeftPlayer* pLeftPlayer, CRightPlayer* pRightPlayer, CBasePlayer* pBasePlayer, CTriangle* pTriangle);
	void UpdateGame(CLeftPlayer* pLeftPlayer, CRightPlayer* pRightPlayer, CBasePlayer* pBasePlayer, CTriangle* pTriangle);
	void CrossPlayer(CLeftPlayer* pLeftPlayer, CRightPlayer* pRightPlayer, CBasePlayer* pBasePlayer);
	void CrossBase(CLeftPlayer* pLeftPlayer, CRightPlayer* pRightPlayer, CBasePlayer* pBasePlayer, CTriangle* pTriangle);
	void PositionConfirmation(CLeftPlayer* pLeftPlayer, CRightPlayer* pRightPlayer, CBasePlayer* pBasePlayer, CTriangle* pTriangle);
	void SetDefaultPosition(CLeftPlayer* pLeftPlayer, CRightPlayer* pRightPlayer, CBasePlayer* pBasePlayer);
	D3DXVECTOR3 m_posLeft;	// Lplayer位置
	D3DXVECTOR3 m_posRight;	// Rplayer位置
	D3DXVECTOR3 m_posBase;	// Bplayer位置
};

#endif // !_PLAYER_MANAGER_H_