//========================================================
// 
// 巡回敵処理[enemy_patrol.h]
// Author : Kajino Hiyori
//
//========================================================
#ifndef _ENEMY_PATROL_H_
#define	_ENEMY_PATROL_H_
//=============================
// インクルードファイル
//=============================
#include "main.h"
#include "enemy.h"
#include "meshcylinder.h"

//=============================
// マクロ定義
//=============================
#define ROUTE_NUM	(4)	// 目的地の数

//=============================
// 前方宣言
//=============================
class CMeshCylinder;	// メッシュシリンダークラス
class CLeftPlayer;		// Lplayerクラス
class CRightPlayer;		// Rplayerクラス
class CBasePlayer;		// Bplayerクラス
class CMeshField;		// メッシュフィールドクラス

//=============================
// 巡回敵クラス
//=============================
class CPatrol : public CEnemy
{
public:
	typedef enum
	{
		MOVETYPE_SQUARE = 0,	// 矩形移動
		MOVETYPE_CIRCLE,		// 円形移動
		MOVETYPE_MAX
	}MOVETYPE;

	static CPatrol* Create(D3DXVECTOR3 pos, D3DXVECTOR3 rot, TYPE type);
	CPatrol(CObject::PRIORITY priority = CObject::PRIORITY_CHARACTOR);
	~CPatrol();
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
	void CollisionMesh(CMeshField* pMeshField);
	void UpdateAppear(CMeshField* pMeshField);
	void UpdatePatrol(CLeftPlayer* pLeftPlayer, CRightPlayer* pRightPlayer, CBasePlayer* pBasePlayer);
	void UpdateHoming(CLeftPlayer* pLeftPlayer, CRightPlayer* pRightPlayer, CBasePlayer* pBasePlayer);
	void GenericUpdate(void);
	int SetDestPoint(D3DXVECTOR3 pos);
	D3DXVECTOR3 SetRotation(CBasePlayer* pBasePlayer);
	void UpdateTutorial(void);
	void UpdateGame(void);
	void UpdateResult(void);
	MOVETYPE m_moveType;	// 移動方法
	D3DXVECTOR3 m_posCenter;	// 中央座標
	D3DXVECTOR3 m_posDest;	// 目的地
	D3DXVECTOR3 m_posRoute[ROUTE_NUM];	// 軌道設定[矩形移動の場合]
	int m_nDestIdx;			// 目的地のインデックス
	float m_fRadius;		// 軌道設定[円形移動の場合]
	float m_fAngle;			// 軌道設定[円形移動の場合]
	D3DXVECTOR3	m_posOld;	// モデルの1フレーム前の位置
	D3DXVECTOR3	m_move;		// モデルの移動量
	D3DXVECTOR3	m_rotDest;	// モデルの目的の向き
	float m_fSpeed;	// 速度
	float m_fSpeedCounter;	// 移動速度管理
	bool m_bKnockback;		// ノックバック管理
	bool m_bPatrolState;	// パトロールカウンター
	CMeshCylinder* m_pCylinder;	// シリンダー情報
};

#endif