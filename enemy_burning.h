//========================================================
// 
// 高速燃焼敵処理[enemy_burning.h]
// Author : Kajino Hiyori
//
//========================================================
#ifndef _ENEMY_BURNING_H_
#define	_ENEMY_BURNING_H_
//=============================
// インクルードファイル
//=============================
#include "main.h"
#include "enemy.h"
#include "meshcylinder.h"

//=============================
// 前方宣言
//=============================
class CMeshCylinder;	// メッシュシリンダークラス
class CLeftPlayer;		// Lplayerクラス
class CRightPlayer;		// Rplayerクラス
class CBasePlayer;		// Bplayerクラス
class CMeshField;		// メッシュフィールドクラス

//=============================
// 高速燃焼敵クラス
//=============================
class CBurning : public CEnemy
{
public:
	static CBurning* Create(D3DXVECTOR3 pos, D3DXVECTOR3 rot, TYPE type);
	CBurning(CObject::PRIORITY priority = CObject::PRIORITY_CHARACTOR);
	~CBurning();
	HRESULT Init(void) { return S_OK; }
	HRESULT Init(D3DXVECTOR3 pos, D3DXVECTOR3 rot, TYPE type);
	void Uninit(void);
	void Update(void);
	void Draw(void);
	void DestroyCylinder(void) { m_pCylinder->Release(); m_pCylinder = NULL; }
	void SetSpeed(float fSpeed) { m_fSpeed = fSpeed; }
private:
	bool CollisionPlayers(CLeftPlayer* pLeftPlayer, CRightPlayer* pRightPlayer, CBasePlayer* pBasePlayer);
	bool CollisionObsculate(D3DXVECTOR3* pPos, D3DXVECTOR3 posOld, D3DXVECTOR3* pMove);
	D3DXVECTOR3 SetRotation(CBasePlayer* pBasePlayer);
	void CollisionMesh(CMeshField* pMeshField);
	void UpdateAppear(void);
	void UpdateWaiting(CLeftPlayer* pLeftPlayer, CRightPlayer* pRightPlayer, CBasePlayer* pBasePlayer);
	void UpdateHoming(CLeftPlayer* pLeftPlayer, CRightPlayer* pRightPlayer, CBasePlayer* pBasePlayer, D3DXVECTOR3 vecMove);
	void GenericUpdate(void);
	void UpdateTutorial(void);
	void UpdateGame(void);
	void UpdateResult(void);
	D3DXVECTOR3 m_posDest;		// 目的地
	D3DXVECTOR3	m_posOld;		// モデルの1フレーム前の位置
	D3DXVECTOR3	m_move;			// モデルの移動量
	D3DXVECTOR3	m_rotDest;		// モデルの目的の向き
	float m_fSpeed;				// 速度
	float m_fSpeedCounter;		// 移動速度管理
	bool m_bKnockback;			// ノックバック管理
	CMeshCylinder* m_pCylinder;	// シリンダー情報
};

#endif