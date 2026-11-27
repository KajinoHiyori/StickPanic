//========================================================
// 
// 巡回敵処理[enemy_patrol.cpp]
// 規定の範囲を巡回するが、一定距離近づくと追尾
// 巡回路から大きく外れると巡回に戻る
// Author : Kajino Hiyori
//
//========================================================
//=============================
// インクルードファイル
//=============================
#include "enemy_patrol.h"
#include "camera.h"
#include "input.h"
#include "color.h"
#include "renderer.h"
#include "manager.h"
#include "texture.h"
#include "meshfield.h"
#include "baseplayer.h"
#include "leftplayer.h"
#include "rightplayer.h"
#include "scene.h"
#include "title.h"
#include "tutorial.h"
#include "game.h"
#include "result.h"
#include "obsculate.h"
#include "debugproc.h"

//=============================
// マクロ定義
//=============================
#define SPEED_CHANGER	(0.05f)		// 移動速度管理
#define INERTIA			(0.3f)		// 回転慣性
#define SPEED			(5.5f)		// 移動速度
#define HOMING_SPEED	(1.5f)		// ホーミング速度
#define HOMING_RADIUS	(600.0f)	// 規定範囲内にプレイヤーが来たらホーミング
#define GET				(50.0f)		// 規定範囲内にプレイヤーが来たら獲得
#define FRAME			(390.0f)	// フレーム処理
#define ATTACK_LINE		(100.0f)	// 攻撃開始範囲
#define PATROL_SIZE		(30.0f)		// 当たり判定サイズ
#define RUNNNING_HEIGHT	(100.0f)	// 当たり判定[高さ]
#define ATTACK			(3)			// 攻撃力
#define SHADOW_SIZE		(30.0f)		// 影の大きさ
#define LIFE			(100)		// 体力
#define PATROL_AREA		(700.0f)	// 巡回範囲[この範囲を出た場合巡回に戻る]
#define SQUARE_SIZE		(400.0f)	// 移動範囲[矩形]
#define DEST_CHANGER	(100.0f)	// 目的地変更[矩形]
#define FLOATING		(100.0f)	// 浮遊高度
#define PATROL_INTERVAL	(10)		// 追尾から戻った際のカウンター
#define SPEED_MIN		(1.5f)		// リザルト速度

//=============================
// コンストラクタ
//=============================
CPatrol::CPatrol(CObject::PRIORITY priority) : CEnemy(priority)
{
	// 値のクリア
	m_moveType = MOVETYPE_SQUARE;	// 移動方法
	m_posCenter = INIT_D3DVEC3;		// 中央位置
	m_posDest = INIT_D3DVEC3;		// 目的地
	memset(&m_posRoute[0], 0, sizeof m_posRoute);	// 軌道設定
	m_nDestIdx = 0;		// 目的地のインデックス
	m_fRadius = 0.0f;	// 移動半径
	m_fAngle = 0.0f;	// 移動角度
	m_posOld = INIT_D3DVEC3;	// モデルの1フレーム前の位置
	m_move = INIT_D3DVEC3;		// モデルの移動量
	m_rotDest = INIT_D3DVEC3;	// モデルの目的の向き
	m_fSpeed = 0.0f;		// 移動速度
	m_fSpeedCounter = 0;	// 移動速度管理
	m_bKnockback = false;	// ノックバック管理
	m_bPatrolState = false;	// パトロールステート[次の基準位置に着くまで追尾を行わない]
	m_pCylinder = NULL;		// シリンダー情報
}

//=============================
// デストラクタ
//=============================
CPatrol::~CPatrol()
{

}

//=============================
// 巡回敵生成処理
//=============================
CPatrol* CPatrol::Create(D3DXVECTOR3 pos, D3DXVECTOR3 rot, TYPE type)
{
	CPatrol* pPatrol = NULL;	// オブジェクトへのポインタを用意
	if (pPatrol == NULL)
	{ // NULLが設定できている場合
		pPatrol = new CPatrol;
		if (pPatrol != NULL)
		{ // インスタンス生成に成功した場合
			// 初期化処理
			pPatrol->Init(pos, rot, type);

			return pPatrol;
		}
	}
	// インスタンス生成に失敗
	return NULL;
}

//=============================
// 初期化処理
//=============================
HRESULT CPatrol::Init(D3DXVECTOR3 pos, D3DXVECTOR3 rot, TYPE type)
{
	// 中央位置の設定
	m_posCenter = pos;

	// 移動方法の設定
	int nType = rand() % (int)MOVETYPE_MAX;
	switch (nType)
	{
	case MOVETYPE_SQUARE:	// 矩形移動
		m_posRoute[0] = D3DXVECTOR3(pos.x - SQUARE_SIZE, pos.y, pos.z - SQUARE_SIZE);
		m_posRoute[1] = D3DXVECTOR3(pos.x + SQUARE_SIZE, pos.y, pos.z - SQUARE_SIZE);
		m_posRoute[2] = D3DXVECTOR3(pos.x + SQUARE_SIZE, pos.y, pos.z + SQUARE_SIZE);
		m_posRoute[3] = D3DXVECTOR3(pos.x - SQUARE_SIZE, pos.y, pos.z + SQUARE_SIZE);
		break;

	case MOVETYPE_CIRCLE:	// 円形移動
		m_posRoute[0] = D3DXVECTOR3(pos.x - SQUARE_SIZE, pos.y, pos.z - SQUARE_SIZE);
		m_posRoute[1] = D3DXVECTOR3(pos.x + SQUARE_SIZE, pos.y, pos.z - SQUARE_SIZE);
		m_posRoute[2] = D3DXVECTOR3(pos.x + SQUARE_SIZE, pos.y, pos.z + SQUARE_SIZE);
		m_posRoute[3] = D3DXVECTOR3(pos.x - SQUARE_SIZE, pos.y, pos.z + SQUARE_SIZE);
		break;
	}

	// モデルを用意
	CEnemy::Init(m_posRoute[0], rot, type);	// 敵の初期化処理
	D3DXVECTOR3 move = INIT_D3DVEC3;
	m_fSpeed = SPEED;
	m_fSpeedCounter = 0.0f;

	// 影の生成
	SetShadow(m_posRoute[0], rot, SHADOW_SIZE, SHADOW_SIZE);

	// 寿命の設定
	SetLife(LIFE);

	// モーションの設定
	SetMotion(CEnemy::MOTIONTYPE_NUTORAL, false, ENEMY_BRENDFRAME);

	// 円柱の用意
	m_pCylinder = CMeshCylinder::Create(m_posRoute[0], INIT_D3DVEC3, COLOR_RED, CYLINDER_RADIUS, CYLINDER_HEIGHT);

	// 目的地のインデックスを設定
	m_nDestIdx = 1;
	SetJump(true);

	return S_OK;
}

//=============================
// 終了処理
//=============================
void CPatrol::Uninit(void)
{
	if (m_pCylinder != NULL)
	{ // シリンダー破棄
		m_pCylinder->Release();
		m_pCylinder = NULL;
	}

	// オブジェクト破棄
	CEnemy::Uninit();
}

//=============================
// 更新処理
//=============================
void CPatrol::Update(void)
{
	// シーン情報取得
	CScene::MODE mode = CManager::GetMode();

	// 過去の位置を保存
	m_posOld = CEnemy::GetPosition();

	// シーンによって処理を変更
	switch (mode)
	{
	case CScene::MODE_TITLE:	// タイトル

		break;

	case CScene::MODE_TUTORIAL:	// チュートリアル
		// チュートリアル処理
		UpdateTutorial();
		break;

	case CScene::MODE_GAME:	// ゲーム
		// ゲーム処理
		UpdateGame();
		break;

	case CScene::MODE_RESULT:	// リザルト
		// リザルト処理
		UpdateResult();
		break;
	}

	// 敵更新処理
	CEnemy::Update();
}

//=============================
// 描画処理
//=============================
void CPatrol::Draw(void)
{
	// 巡回敵の描画
	CEnemy::Draw();
}

//=============================
// プレイヤーとの当たり判定
//=============================
bool CPatrol::CollisionPlayers(CLeftPlayer* pLeftPlayer, CRightPlayer* pRightPlayer, CBasePlayer* pBasePlayer)
{
	// シーン情報を取得
	CScene* pScene = CManager::GetScene();
	CGame* pGame = static_cast<CGame*>(pScene);

	if (pGame->GetState() != CGame::STATE_GAMING)
	{ // 終了状態で早期リターン
		return false;
	}

	bool bAttack = false;	// 攻撃の有無

	// 自身の座標取得
	D3DXVECTOR3 pos = CEnemy::GetPosition();

	// プレイヤーの情報取得
	D3DXVECTOR3 posBase = pBasePlayer->GetPosition();	// 基点位置
	float fDistanceBase = ((pos.x - posBase.x) * (pos.x - posBase.x)) + ((pos.z - posBase.z) * (pos.z - posBase.z));
	fDistanceBase = sqrtf(fDistanceBase);	// Bplayerとの距離
	D3DXVECTOR3 posLeft = pLeftPlayer->GetPosition();	// Lplayerの位置
	float fDistanceLeft = ((pos.x - posLeft.x) * (pos.x - posLeft.x)) + ((pos.z - posLeft.z) * (pos.z - posLeft.z));
	fDistanceLeft = sqrtf(fDistanceLeft);	// Lplayerとの距離
	D3DXVECTOR3 posRight = pRightPlayer->GetPosition();	// Rplayerの位置
	float fDistanceRight = ((pos.x - posRight.x) * (pos.x - posRight.x)) + ((pos.z - posRight.z) * (pos.z - posRight.z));
	fDistanceRight = sqrtf(fDistanceRight);	// Rplayerとの距離

	if (m_bKnockback == false)
	{
		if (fDistanceBase < ATTACK_LINE)
		{ // 攻撃ラインに到達
			m_bKnockback = true;
			m_move.x *= ATTACK_KNOCKBACK;
			m_move.y = 0.0f;
			m_move.z *= ATTACK_KNOCKBACK;
			pBasePlayer->DisLife(ATTACK);
			bAttack = true;
		}
		else if (fDistanceLeft < ATTACK_LINE)
		{ // 攻撃ラインに到達
			m_bKnockback = true;
			m_move.x *= ATTACK_KNOCKBACK;
			m_move.y = 0.0f;
			m_move.z *= ATTACK_KNOCKBACK;
			pLeftPlayer->DisLife(ATTACK);
			bAttack = true;
		}
		else if (fDistanceRight < ATTACK_LINE)
		{ // 攻撃ラインに到達
			m_bKnockback = true;
			m_move.x *= ATTACK_KNOCKBACK;
			m_move.y = 0.0f;
			m_move.z *= ATTACK_KNOCKBACK;
			pRightPlayer->DisLife(ATTACK);
			bAttack = true;
		}
	}
	return bAttack;
}

//=============================
// 障害物との衝突判定
//=============================
bool CPatrol::CollisionObsculate(D3DXVECTOR3* pPos, D3DXVECTOR3 posOld, D3DXVECTOR3* pMove)
{
	bool bCollision = false;
	for (int nCntPriority = 0; nCntPriority < MAX_PRIORITY; nCntPriority++)
	{
		CObject* pObject = GetTop(nCntPriority);	// 先頭アドレスを取得

		while (pObject != NULL)
		{ // 次のオブジェクトがある限りループ
			CObject* pObjectNext = pObject->GetNext();	// 次のオブジェクトへのポインタを設定
			bool bOneCollision = false;
			// オブジェクトとの当たり判定
			if (pObject->GetType() == CObject::TYPE_OBSCURATE)
			{ // 障害物の場合
				CObsculate* pObsculate = static_cast<CObsculate*>(pObject);
				bOneCollision = pObsculate->CollisionOther(pPos, posOld, PATROL_SIZE, RUNNNING_HEIGHT);	// 当たり判定
				if (bOneCollision == true)
				{
					// 衝突し続けるのを防ぐ
					if (pMove->x < 0.0f)
					{
						pMove->x += -1.0f;
					}
					else
					{
						pMove->x += 1.0f;
					}
					if (pMove->z < 0.0f)
					{
						pMove->z += -1.0f;
					}
					else
					{
						pMove->z += 1.0f;
					}
					bCollision = true;
				}
			}
			pObject = pObjectNext;	// NULL判定を行う
		}
	}
	return bCollision;
}

//=============================
// メッシュフィールドとの判定
//=============================
void CPatrol::CollisionMesh(CMeshField* pMeshField)
{
	// 自身の情報取得
	D3DXVECTOR3 pos = CEnemy::GetPosition();
	
	float fHeight = pMeshField->GetHeight(pos);
	if (fHeight >= pos.y - FLOATING)
	{
		pos.y = pMeshField->GetHeight(pos) + FLOATING;
		SetJump(false);
	}

	// 位置更新
	CEnemy::SetPosition(pos);
}

//=============================
// 出現時の更新処理
//=============================
void CPatrol::UpdateAppear(CMeshField* pMeshField)
{
	D3DXVECTOR3 pos = CEnemy::GetPosition();
	
	float fHeight = pMeshField->GetHeight(pos);
	m_move.y -= GRAVITY * 2.0f;
	if (fHeight >= pos.y - FLOATING || GetJump() == false)
	{
		// 接地&&巡回設定
		SetState(STATE_PATROL);
		SetMotion(MOTIONTYPE_MOVE, true, ENEMY_BRENDFRAME);
		SetJump(false);
		// シリンダーの破棄
		m_pCylinder->Release();
		m_pCylinder = NULL;
	}
}

//=============================
// 巡回中の更新処理
//=============================
void CPatrol::UpdatePatrol(CLeftPlayer* pLeftPlayer, CRightPlayer* pRightPlayer, CBasePlayer* pBasePlayer)
{
	// 自身の情報取得
	D3DXVECTOR3 pos = CEnemy::GetPosition();
	D3DXVECTOR3 rot = CEnemy::GetRotation();

	// 各プレイヤー情報
	D3DXVECTOR3 posBase = pBasePlayer->GetPosition();
	float fDistanceBase = sqrtf(((pos.x - posBase.x) * (pos.x - posBase.x)) + ((pos.z - posBase.z) * (pos.z - posBase.z)));
	D3DXVECTOR3 posLeft = pLeftPlayer->GetPosition();
	float fDistanceLeft = sqrtf(((pos.x - posLeft.x) * (pos.x - posLeft.x)) + ((pos.z - posLeft.z) * (pos.z - posLeft.z)));
	D3DXVECTOR3 posRight = pRightPlayer->GetPosition();
	float fDistanceRight = sqrtf(((pos.x - posRight.x) * (pos.x - posRight.x)) + ((pos.z - posRight.z) * (pos.z - posRight.z)));

	D3DXVECTOR3 vecMove = INIT_D3DVEC3;
	float fDiffRot = 0.0f;	// 角度差分
	float fDistanceArea = (pos.x - m_posCenter.x) * (pos.x - m_posCenter.x) + (pos.z - m_posCenter.z) * (pos.z - m_posCenter.z);
	fDistanceArea = sqrtf(fDistanceArea);	// 目的地変更範囲を計算
	float fDistanceDest = 0.0f;	// 目的地までの距離

	// 目的地の設定
	m_posDest = m_posRoute[m_nDestIdx];
	fDistanceDest = ((m_posRoute[m_nDestIdx].x - pos.x) * (m_posRoute[m_nDestIdx].x - pos.x) + (m_posRoute[m_nDestIdx].z - pos.z) * (m_posRoute[m_nDestIdx].z - pos.z));
	fDistanceDest = sqrtf(fDistanceDest);
	// もし一定範囲まで近づいたら目的地を変更
	if (fDistanceDest < DEST_CHANGER)
	{
		m_nDestIdx++;
		m_nDestIdx = m_nDestIdx % ROUTE_NUM;
		m_bPatrolState = true;
	}
	vecMove = m_posDest - pos;	// 移動ベクトル
	D3DXVec3Normalize(&vecMove, &vecMove);	// 正規化

	// 向きの更新
	m_rotDest.y = atan2f(-vecMove.x, -vecMove.z);
	// Rplayerの方向を補正
	fDiffRot = AngleNormalize(m_rotDest.y - rot.y);	// 差分を計算
	rot.y += (fDiffRot)*CORRECTION_ROT;
	rot.y = AngleNormalize(rot.y);
	CEnemy::SetRotation(rot);
	m_move = vecMove * m_fSpeed;	// 移動量の更新
	m_move.y = 0.0f;
	if ((fDistanceBase < HOMING_RADIUS || fDistanceLeft < HOMING_RADIUS || fDistanceRight < HOMING_RADIUS) && fDistanceArea <= PATROL_AREA && m_bPatrolState == true)
	{ // 追従開始ラインを越えた&&追尾範囲内&&巡回に出てから一定時間経過
		SetState(CEnemy::STATE_HOMING);
	}
}

//=============================
// 追尾中の更新処理
//=============================
void CPatrol::UpdateHoming(CLeftPlayer* pLeftPlayer, CRightPlayer* pRightPlayer, CBasePlayer* pBasePlayer)
{
	// 自身の情報取得
	D3DXVECTOR3 pos = CEnemy::GetPosition();
	D3DXVECTOR3 rot = CEnemy::GetRotation();

	// 各プレイヤー情報
	D3DXVECTOR3 posBase = pBasePlayer->GetPosition();
	float fDistanceBase = sqrtf(((pos.x - posBase.x) * (pos.x - posBase.x)) + ((pos.z - posBase.z) * (pos.z - posBase.z)));
	D3DXVECTOR3 posLeft = pLeftPlayer->GetPosition();
	float fDistanceLeft = sqrtf(((pos.x - posLeft.x) * (pos.x - posLeft.x)) + ((pos.z - posLeft.z) * (pos.z - posLeft.z)));
	D3DXVECTOR3 posRight = pRightPlayer->GetPosition();
	float fDistanceRight = sqrtf(((pos.x - posRight.x) * (pos.x - posRight.x)) + ((pos.z - posRight.z) * (pos.z - posRight.z)));

	D3DXVECTOR3 vecMove = INIT_D3DVEC3;
	float fDiffRot = 0.0f;	// 角度差分
	float fDistanceArea = (pos.x - m_posCenter.x) * (pos.x - m_posCenter.x) + (pos.z - m_posCenter.z) * (pos.z - m_posCenter.z);
	fDistanceArea = sqrtf(fDistanceArea);	// 目的地変更範囲を計算
	float fDistanceDest = 0.0f;	// 目的地までの距離

	// 目的地の設定
	m_posDest = pBasePlayer->GetPosition();

	vecMove = m_posDest - pos;	// 移動ベクトル
	D3DXVec3Normalize(&vecMove, &vecMove);	// 正規化

	// 向きの更新
	m_rotDest.y = atan2f(-vecMove.x, -vecMove.z);
	// Rplayerの方向を補正
	fDiffRot = AngleNormalize(m_rotDest.y - rot.y);	// 差分を計算
	rot.y += (fDiffRot)*CORRECTION_ROT;
	rot.y = AngleNormalize(rot.y);
	CEnemy::SetRotation(rot);

	// 追尾
	if (m_bKnockback == true)
	{
		if (m_move.x >= -CANMOVE && m_move.x <= CANMOVE		// 移動量X判定
			&& m_move.z >= -CANMOVE && m_move.z <= CANMOVE)	// 移動量Z判定
		{ // 一定時間経過
			m_bKnockback = false;
		}
	}
	else if (m_bKnockback == false)
	{ // ノックバックでなければ移動方向を設定
		m_move = vecMove;
		m_move.y = 0.0f;
		m_move.x *= m_fSpeed;
		m_move.z *= m_fSpeed;
	}

	// 巡回範囲を越えたら巡回に戻る
	if (fDistanceArea > PATROL_AREA)
	{ // 一番近い軌跡を目指す
		m_nDestIdx = SetDestPoint(pos);
		SetState(CEnemy::STATE_PATROL);
		m_bPatrolState = false;
	}
}

//=============================
// 汎用的な更新処理
//=============================
void CPatrol::GenericUpdate(void)
{
	D3DXVECTOR3 pos = CEnemy::GetPosition();

	// 重力
	m_move.y -= GRAVITY * 2.0f;
	pos += m_move;

	// 移動量の更新
	m_move.x += (0.0f - m_move.x) * CORRECTION_MOVE;
	m_move.y += (0.0f - m_move.y) * CORRECTION_MOVE;
	m_move.z += (0.0f - m_move.z) * CORRECTION_MOVE;

	// 位置更新
	CEnemy::SetPosition(pos);
}

//=============================
// 最短の目的地を設定
//=============================
int CPatrol::SetDestPoint(D3DXVECTOR3 pos)
{
	float fRoute[ROUTE_NUM];
	float fRouteLocal[ROUTE_NUM];
	for (int nCntRoute = 0; nCntRoute < ROUTE_NUM; nCntRoute++)
	{
		fRoute[nCntRoute] = (pos.x - m_posRoute[nCntRoute].x) * (pos.x - m_posRoute[nCntRoute].x) + (pos.z - m_posRoute[nCntRoute].z) * (pos.z - m_posRoute[nCntRoute].z);
		fRoute[nCntRoute] = sqrtf(fRoute[nCntRoute]);
		fRouteLocal[nCntRoute] = fRoute[nCntRoute];	// 別個で保管
	}

	// ソート処理
	float fSub = 0.0f; // 判定用仮代入

	for (int nCount = 0; nCount < ROUTE_NUM; nCount++)
	{
		for (int nCount1 = 0; nCount1 < ROUTE_NUM; nCount1++)
		{
			if (fRoute[nCount] > fRoute[nCount1])
			{ // 先頭要素が判定中の要素より大きい場合、入れ替える
				fSub = fRoute[nCount];				// 仮代入に先頭要素を代入
				fRoute[nCount] = fRoute[nCount1];	// 判定した数字を先頭要素に代入する
				fRoute[nCount1] = fSub;				// 数値を戻す
			}
		}
	}

	// 最大値を設定
	for (int nCount = 0; nCount < ROUTE_NUM; nCount++)
	{
		if (fRouteLocal[ROUTE_NUM - 1] == fRoute[nCount])
		{
			return nCount;
		}
	}

	return -1;	// ERROR
}

//=============================
// 向きを設定
//=============================
D3DXVECTOR3 CPatrol::SetRotation(CBasePlayer* pBasePlayer)
{
	// 現在の情報を取得
	D3DXVECTOR3 pos = CEnemy::GetPosition();
	D3DXVECTOR3 rot = CEnemy::GetRotation();

	// 目的地の設定
	m_posDest = pBasePlayer->GetPosition();
	D3DXVECTOR3 vecMove = m_posDest - pos;	// 移動ベクトル
	D3DXVec3Normalize(&vecMove, &vecMove);	// 正規化

	// 向きの更新
	m_rotDest.y = atan2f(-vecMove.x, -vecMove.z);
	// Rplayerの方向を補正
	float fRotDiffKey = AngleNormalize(m_rotDest.y - rot.y);	// 差分を計算
	rot.y += (fRotDiffKey)*CORRECTION_ROT;
	rot.y = AngleNormalize(rot.y);

	// 向きを更新
	CEnemy::SetRotation(rot);

	return vecMove;	// 移動方向を返す
}

//=============================
// チュートリアル処理
//=============================
void CPatrol::UpdateTutorial(void)
{
	// シーン情報を取得
	CScene* pScene = CManager::GetScene();
	CTutorial* pTutorial = static_cast<CTutorial*>(pScene);

	if (pTutorial->GetState() == CGame::STATE_CLEAR || pTutorial->GetState() == CGame::STATE_LOSER)
	{ // 終了状態で早期リターン
		return;
	}

	// 各プレイヤー情報
	CBasePlayer* pBasePlayer = pTutorial->GetBasePlayer();	// Bplayer
	CLeftPlayer* pLeftPlayer = pTutorial->GetLeftPlayer();	// Lplayer
	CRightPlayer* pRightPlayer = pTutorial->GetRightPlayer();	// Rplayer
	// フィールド情報
	CMeshField* pMeshField = pTutorial->GetMeshField();

	// ステートに応じて処理を変更
	switch (GetState())
	{
	case STATE_APPEAR:	// 出現中
		// 出現時の更新処理
		UpdateAppear(pMeshField);
		break;

	case STATE_PATROL:	// 巡回中
		// 巡回中の更新処理
		UpdatePatrol(pLeftPlayer, pRightPlayer, pBasePlayer);
		break;

	case STATE_HOMING:	// 追尾中
		// 追従中の更新処理
		UpdateHoming(pLeftPlayer, pRightPlayer, pBasePlayer);
		break;
	}

	// 現在地の取得
	D3DXVECTOR3 pos = CEnemy::GetPosition();

	// 障害物との当たり判定
	bool bCollision = CollisionObsculate(&pos, m_posOld, &m_move);
	if (bCollision == true)
	{
		m_move.x *= -1.0f;
		m_move.z *= -1.0f;
		m_bKnockback = true;
	}

	// 汎用的な更新処理
	GenericUpdate();

	// オブジェクト3Dとの当たり判定
	CollisionMesh(pMeshField);

	// プレイヤーとの当たり判定
	CollisionPlayers(pLeftPlayer, pRightPlayer, pBasePlayer);
}

//=============================
// ゲーム処理
//=============================
void CPatrol::UpdateGame(void)
{
	// シーン情報を取得
	CScene* pScene = CManager::GetScene();
	CGame* pGame = static_cast<CGame*>(pScene);

	if (pGame->GetState() == CGame::STATE_CLEAR || pGame->GetState() == CGame::STATE_LOSER || pGame->GetEneblePause() == true)
	{ // 終了状態で早期リターン
		return;
	}

	// 各プレイヤー情報
	CBasePlayer* pBasePlayer = pGame->GetBasePlayer();	// Bplayer
	CLeftPlayer* pLeftPlayer = pGame->GetLeftPlayer();	// Lplayer
	CRightPlayer* pRightPlayer = pGame->GetRightPlayer();	// Rplayer
	// フィールド情報
	CMeshField* pMeshField = pGame->GetMeshField();

	// ステートに応じて処理を変更
	switch (GetState())
	{
	case STATE_APPEAR:	// 出現中
		// 出現時の更新処理
		UpdateAppear(pMeshField);
		break;

	case STATE_PATROL:	// 巡回中
		// 巡回中の更新処理
		UpdatePatrol(pLeftPlayer, pRightPlayer, pBasePlayer);
		break;

	case STATE_HOMING:	// 追尾中
		// 追従中の更新処理
		UpdateHoming(pLeftPlayer, pRightPlayer, pBasePlayer);
		break;
	}
	
	// 現在地の取得
	D3DXVECTOR3 pos = CEnemy::GetPosition(); 

	// 障害物との当たり判定
	bool bCollision = CollisionObsculate(&pos, m_posOld, &m_move);
	if (bCollision == true)
	{
		m_move.x *= -1.0f;
		m_move.z *= -1.0f;
		m_bKnockback = true;
	}

	// 汎用的な更新処理
	GenericUpdate();

	// オブジェクト3Dとの当たり判定
	CollisionMesh(pMeshField);

	// プレイヤーとの当たり判定
	CollisionPlayers(pLeftPlayer, pRightPlayer, pBasePlayer);
}

//=============================
// リザルト処理
//=============================
void CPatrol::UpdateResult(void)
{
	// 向きを反映
	D3DXVECTOR3 vecMove = SetRotation(static_cast<CResult*>(CManager::GetScene())->GetBasePlayer());

	// 速度変更
	m_fSpeedCounter += SPEED_CHANGER;
	m_fSpeedCounter = AngleNormalize(m_fSpeedCounter);
	m_fSpeed = sinf(m_fSpeedCounter) * SPEED_MIN;	// sin曲線で速度を変化させる
	if (m_fSpeed <= 0.0f)	// 0.0fを下回ったら正に戻す
	{
		m_fSpeed *= -1.0f;
	}

	// 追尾
	m_move = vecMove;
	m_move.x *= m_fSpeed;
	m_move.z *= m_fSpeed;

	// 汎用的な更新処理
	GenericUpdate();

	// メッシュフィールドと判定
	CollisionMesh(static_cast<CResult*>(CManager::GetScene())->GetMeshField());
}