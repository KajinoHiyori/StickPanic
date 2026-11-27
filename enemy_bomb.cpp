//========================================================
// 
// 爆発敵処理[enemy_bomb.cpp]
// 一定距離に近づくと追従
// ただし、離れすぎた場合追尾を停止する
// Author : Kajino Hiyori
//
//========================================================
//=============================
// インクルードファイル
//=============================
#include "enemy_bomb.h"
#include "obsculate.h"
#include "camera.h"
#include "input.h"
#include "color.h"
#include "debugproc.h"
#include "renderer.h"
#include "manager.h"
#include "texture.h"
#include "meshfield.h"
#include "baseplayer.h"
#include "leftplayer.h"
#include "rightplayer.h"
#include "particle.h"
#include "scene.h"
#include "title.h"
#include "tutorial.h"
#include "game.h"
#include "result.h"
#include "sound.h"

//=============================
// マクロ定義
//=============================
#define SPEED_CHANGER	(0.05f)		// 移動速度管理
#define INERTIA			(0.3f)		// 回転慣性
#define SPEED			(1.5f)		// 移動速度
#define HOMING_SPEED	(1.5f)		// ホーミング速度
#define HOMING_RADIUS	(200.0f)	// 規定範囲内にプレイヤーが来たらホーミング
#define GET				(50.0f)		// 規定範囲内にプレイヤーが来たら獲得
#define EXPLOSION_LINE	(150.0f)	// 爆発開始範囲
#define BOMB_SIZE		(60.0f)		// 当たり判定サイズ
#define BOMB_HEIGHT		(80.0f)		// 当たり判定[高さ]
#define ATTACK			(10)		// 攻撃力
#define HIT				(5)			// LRplayerとの衝突
#define PARTICLE_LIFE	(30)		// パーティクル寿命
#define SHADOW_SIZE		(60.0f)		// 影の大きさ
#define LIFE			(100)		// 体力
#define BOMB_HOMING		(400.0f)	// ボムの追尾処理
#define STOP_HOMING		(600.0f)	// 追尾停止距離
#define ATTACK_LINE		(100.0f)	// LRplayerとの衝突判定

//=============================
// コンストラクタ
//=============================
CBomb::CBomb(CObject::PRIORITY priority) : CEnemy(priority)
{
	// 値のクリア
	m_posDest = INIT_D3DVEC3;	// 目的地
	m_posOld = INIT_D3DVEC3;	// モデルの1フレーム前の位置
	m_move = INIT_D3DVEC3;		// モデルの移動量
	m_rotDest = INIT_D3DVEC3;	// モデルの目的の向き
	m_fSpeed = 0.0f;		// 移動速度
	m_fSpeedCounter = 0;	// 移動速度管理
	m_bKnockback = false;	// ノックバック管理
	m_pCylinder = NULL;		// シリンダー情報
}

//=============================
// デストラクタ
//=============================
CBomb::~CBomb()
{

}

//=============================
// 爆発敵生成処理
//=============================
CBomb* CBomb::Create(D3DXVECTOR3 pos, D3DXVECTOR3 rot, TYPE type)
{
	CBomb* pBomb = NULL;	// オブジェクトへのポインタを用意
	if (pBomb == NULL)
	{ // NULLが設定できている場合
		pBomb = new CBomb;
		if (pBomb != NULL)
		{ // インスタンス生成に成功した場合
			// 初期化処理
			pBomb->Init(pos, rot, type);

			return pBomb;
		}
	}
	// インスタンス生成に失敗
	return NULL;
}

//=============================
// 初期化処理
//=============================
HRESULT CBomb::Init(D3DXVECTOR3 pos, D3DXVECTOR3 rot, TYPE type)
{
	// モデルを用意
	CEnemy::Init(pos, rot, type);		// 敵の初期化処理
	D3DXVECTOR3 move = INIT_D3DVEC3;	// 移動量の初期化
	m_fSpeed = SPEED;					// 速度設定
	m_fSpeedCounter = 0.0f;				// 速度変更管理

	// 影の生成
	SetShadow(pos, rot, SHADOW_SIZE, SHADOW_SIZE);

	// 寿命の設定
	SetLife(LIFE);

	// モーション設定
	SetMotion(MOTIONTYPE_NUTORAL, false, ENEMY_BRENDFRAME);

	// 円柱の用意
	m_pCylinder = CMeshCylinder::Create(pos, INIT_D3DVEC3, COLOR_RED, CYLINDER_RADIUS, CYLINDER_HEIGHT);

	return S_OK;
}

//=============================
// 終了処理
//=============================
void CBomb::Uninit(void)
{
	if (m_pCylinder != NULL)
	{ // シリンダー破棄
		m_pCylinder->Release();
		m_pCylinder = NULL;
	}

	// 敵破棄
	CEnemy::Uninit();
}

//=============================
// 更新処理
//=============================
void CBomb::Update(void)
{
	// シーン情報取得
	CScene::MODE mode = CManager::GetMode();
	
	// 現在地の取得
	D3DXVECTOR3 pos = CEnemy::GetPosition();
	// 過去の位置を保存
	m_posOld = pos;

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
void CBomb::Draw(void)
{
	// 爆発敵の描画
	CEnemy::Draw();
}

//=============================
// プレイヤーとの当たり判定
//=============================
bool CBomb::CollisionPlayers(CLeftPlayer* pLeftPlayer, CRightPlayer* pRightPlayer, CBasePlayer* pBasePlayer)
{
	bool bBomb = false;

	// 自身の状態を取得
	if (CEnemy::GetJump() == true)
	{
		return false;
	}

	// 自身の座標取得
	D3DXVECTOR3 pos = CEnemy::GetPosition();

	// Bplayerの情報取得
	D3DXVECTOR3 posBase = pBasePlayer->GetPosition();
	float fDistanceBase = sqrtf(((pos.x - posBase.x) * (pos.x - posBase.x)) + ((pos.z - posBase.z) * (pos.z - posBase.z)));

	// Lplayerの情報取得
	D3DXVECTOR3 posLeft = pLeftPlayer->GetPosition();
	float fDistanceLeft = sqrtf(((pos.x - posLeft.x) * (pos.x - posLeft.x)) + ((pos.z - posLeft.z) * (pos.z - posLeft.z)));

	// Rplayerの情報取得
	D3DXVECTOR3 posRight = pRightPlayer->GetPosition();
	float fDistanceRight = sqrtf(((pos.x - posRight.x) * (pos.x - posRight.x)) + ((pos.z - posRight.z) * (pos.z - posRight.z)));

	// 距離判定
	if (fDistanceBase < EXPLOSION_LINE)	// 爆発ラインに到達
	{ 
		// 体力を減らす
		pBasePlayer->DisLife(ATTACK);
		CParticle::Create(pos, CParticle::TYPE_EXPLOSION, COLOR_ORANGE, PARTICLE_LIFE, true);
		CParticle::Create(pos, CParticle::TYPE_EXPLOSION, COLOR_05fSHADOW, PARTICLE_LIFE, true);
		
		// Lplayerが近くにいたら巻き込む
		if (fDistanceLeft < EXPLOSION_LINE)
		{
			pLeftPlayer->DisLife(ATTACK);	// 体力を減らす
		}
		
		// Rplayerが近くにいたら巻き込む
		if (fDistanceRight < EXPLOSION_LINE)
		{
			pRightPlayer->DisLife(ATTACK);	// 体力を減らす
		}

		// 爆発を生成
		CManager::GetSound()->Play(CSound::SE_BOMB);
		CEnemy::COLORTYPE colorType = CEnemy::GetColorType();
		switch (colorType)
		{
		case CEnemy::COLORTYPE_GREEN:	// 緑
			CParticle::Create(pos, CParticle::TYPE_SMOKE, COLOR_GREENENEMY, PARTICLE_LIFE);
			break;

		case CEnemy::COLORTYPE_VIOLET:	// 緑
			CParticle::Create(pos, CParticle::TYPE_SMOKE, COLOR_VIOLETENEMY, PARTICLE_LIFE);
			break;
		}

		// 自分自身を破棄
		Release();
	}
	else if (fDistanceLeft < ATTACK_LINE)
	{ // 攻撃ラインに到達
		if (m_bKnockback == false)
		{ // ノックバック処理
			m_move.x *= ATTACK_KNOCKBACK;
			if (GetJump() == false)
			{
				m_move.y = JUMP;
				SetJump(true);
			}
			m_move.z *= ATTACK_KNOCKBACK;
		}
		pLeftPlayer->DisLife(HIT);	// 体力を減らす
		m_bKnockback = true;
		bBomb = true;
	}
	else if (fDistanceRight < ATTACK_LINE)
	{ // 攻撃ラインに到達
		if (m_bKnockback == false)
		{  // ノックバック処理
			m_move.x *= ATTACK_KNOCKBACK;
			if (GetJump() == false)
			{
				m_move.y = JUMP;
				SetJump(true);
			}
			m_move.z *= ATTACK_KNOCKBACK;
		}
		pRightPlayer->DisLife(HIT);	// 体力を減らす
		m_bKnockback = true;
		bBomb = true;
	}

	return bBomb;
}

//=============================
// 障害物との衝突判定
//=============================
bool CBomb::CollisionObsculate(D3DXVECTOR3* pPos, D3DXVECTOR3 posOld, D3DXVECTOR3* pMove)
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
				bOneCollision = pObsculate->CollisionOther(pPos, posOld, BOMB_SIZE, BOMB_HEIGHT);	// 当たり判定
				if (bOneCollision == true)
				{
					bCollision = true;
				}
			}
			pObject = pObjectNext;	// NULL判定を行う
		}
	}
	return bCollision;
}

//=============================
// 向きを設定
//=============================
D3DXVECTOR3 CBomb::SetRotation(CBasePlayer* pBasePlayer)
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

	// bombの方向を補正
	float fRotDiffKey = AngleNormalize(m_rotDest.y - rot.y);	// 差分を計算
	rot.y += (fRotDiffKey)*CORRECTION_ROT;
	rot.y = AngleNormalize(rot.y);
	
	// 向きを更新
	CEnemy::SetRotation(rot);

	return vecMove;	// 移動方向を返す
}

//=============================
// メッシュフィールドとの判定
//=============================
void CBomb::CollisionMesh(CMeshField* pMeshField)
{
	// 現在の情報を取得
	D3DXVECTOR3 pos = CEnemy::GetPosition();

	// 高度取得
	float fHeight = pMeshField->GetHeight(pos);
	if (GetJump() == false || fHeight >= pos.y)
	{ // 接地
		pos.y = fHeight;
		SetJump(false);
	}

	// 現在地を更新
	SetPosition(pos);
}

//=============================
// 出現時の更新処理
//=============================
void CBomb::UpdateAppear(void)
{
	// 重力処理
	m_move.y -= GRAVITY * 2.0f;
	if (GetJump() == false)
	{
		// 接地&&待機設定
		SetState(STATE_WAITING);
		// シリンダーの破棄
		m_pCylinder->Release();
		m_pCylinder = NULL;
	}
}

//=============================
// 待機時の更新処理
//=============================
void CBomb::UpdateWaiting(CLeftPlayer* pLeftPlayer, CRightPlayer* pRightPlayer, CBasePlayer* pBasePlayer)
{
	// 自身の情報を取得
	D3DXVECTOR3 pos = CEnemy::GetPosition();

	// 各プレイヤー情報
	D3DXVECTOR3 posBase = pBasePlayer->GetPosition();
	float fDistanceBase = sqrtf(((pos.x - posBase.x) * (pos.x - posBase.x)) + ((pos.z - posBase.z) * (pos.z - posBase.z)));
	D3DXVECTOR3 posLeft = pLeftPlayer->GetPosition();
	float fDistanceLeft = sqrtf(((pos.x - posLeft.x) * (pos.x - posLeft.x)) + ((pos.z - posLeft.z) * (pos.z - posLeft.z)));
	D3DXVECTOR3 posRight = pRightPlayer->GetPosition();
	float fDistanceRight = sqrtf(((pos.x - posRight.x) * (pos.x - posRight.x)) + ((pos.z - posRight.z) * (pos.z - posRight.z)));
	
	if (fDistanceBase < BOMB_HOMING || fDistanceLeft < BOMB_HOMING || fDistanceRight < BOMB_HOMING)
	{ // いずれかのplayerが追従範囲に侵入
		// 追尾設定
		SetState(STATE_HOMING);
		SetMotion(MOTIONTYPE_MOVE, true, ENEMY_BRENDFRAME);
	}
}

//=============================
// 追従時の更新処理
//=============================
void CBomb::UpdateHoming(CLeftPlayer* pLeftPlayer, CRightPlayer* pRightPlayer, CBasePlayer* pBasePlayer, D3DXVECTOR3 vecMove)
{
	// 自身の情報を取得
	D3DXVECTOR3 pos = CEnemy::GetPosition();

	// 各プレイヤー情報
	D3DXVECTOR3 posBase = pBasePlayer->GetPosition();
	float fDistanceBase = sqrtf(((pos.x - posBase.x) * (pos.x - posBase.x)) + ((pos.z - posBase.z) * (pos.z - posBase.z)));
	D3DXVECTOR3 posLeft = pLeftPlayer->GetPosition();
	float fDistanceLeft = sqrtf(((pos.x - posLeft.x) * (pos.x - posLeft.x)) + ((pos.z - posLeft.z) * (pos.z - posLeft.z)));
	D3DXVECTOR3 posRight = pRightPlayer->GetPosition();
	float fDistanceRight = sqrtf(((pos.x - posRight.x) * (pos.x - posRight.x)) + ((pos.z - posRight.z) * (pos.z - posRight.z)));

	if (fDistanceBase > STOP_HOMING && fDistanceLeft > STOP_HOMING && fDistanceRight > STOP_HOMING)
	{ // 一定以上離れたら追尾停止
		SetState(STATE_WAITING);
		SetMotion(MOTIONTYPE_NUTORAL, true, ENEMY_BRENDFRAME);
	}
	else
	{
		// 速度変更
		m_fSpeedCounter += SPEED_CHANGER;
		m_fSpeedCounter = AngleNormalize(m_fSpeedCounter);
		m_fSpeed = sinf(m_fSpeedCounter) * SPEED;	// sin曲線で速度を変化させる
		if (m_fSpeed <= 0.0f)	// 0.0fを下回ったら正に戻す
		{
			m_fSpeed *= -1.0f;
		}

		// 追尾
		if (m_bKnockback == true)
		{
			if (m_move.x >= -CANMOVE && m_move.x <= CANMOVE		// 移動量X判定
				&& m_move.z >= -CANMOVE && m_move.z <= CANMOVE)	// 移動量Z判定
			{ // 一定速度を下回る
				m_bKnockback = false;
			}
		}
		else if (m_bKnockback == false)
		{ // ノックバックでなければ移動方向を設定
			m_move = vecMove;
			m_move.x *= m_fSpeed;
			m_move.z *= m_fSpeed;
		}
	}
}

//=============================
// 汎用的な更新処理
//=============================
void CBomb::GenericUpdate(void)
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
// チュートリアル処理
//=============================
void CBomb::UpdateTutorial(void)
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

	// メッシュフィールド情報を取得
	CMeshField* pMeshField = pTutorial->GetMeshField();

	// 向き/移動方向の設定
	D3DXVECTOR3 vecMove = SetRotation(pBasePlayer);

	// ステートに応じて処理を変更
	switch (GetState())
	{
	case STATE_APPEAR:	// 出現中
		// 出現中の更新処理
		UpdateAppear();
		break;

	case STATE_WAITING:	// 待機中
		// 待機中の更新処理
		UpdateWaiting(pLeftPlayer, pRightPlayer, pBasePlayer);
		break;

	case STATE_HOMING:	// 追尾中
		// 追尾中の更新処理
		UpdateHoming(pLeftPlayer, pRightPlayer, pBasePlayer, vecMove);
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

	// メッシュフィールドと判定
	CollisionMesh(pMeshField);

	// プレイヤーとの当たり判定
	CollisionPlayers(pLeftPlayer, pRightPlayer, pBasePlayer);
}

//=============================
// ゲーム処理
//=============================
void CBomb::UpdateGame(void)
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
	
	// メッシュフィールド情報を取得
	CMeshField* pMeshField = pGame->GetMeshField();

	// 向き/移動方向の設定
	D3DXVECTOR3 vecMove = SetRotation(pBasePlayer);

	// ステートに応じて処理を変更
	switch (GetState())
	{
	case STATE_APPEAR:	// 出現中
		// 出現中の更新処理
		UpdateAppear();
		break;

	case STATE_WAITING:	// 待機中
		// 待機中の更新処理
		UpdateWaiting(pLeftPlayer, pRightPlayer, pBasePlayer);
		break;

	case STATE_HOMING:	// 追尾中
		// 追尾中の更新処理
		UpdateHoming(pLeftPlayer, pRightPlayer, pBasePlayer, vecMove);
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

	// メッシュフィールドと判定
	CollisionMesh(pMeshField);

	// プレイヤーとの当たり判定
	CollisionPlayers(pLeftPlayer, pRightPlayer, pBasePlayer);
}

//=============================
// リザルト[ゲームオーバー]処理
//=============================
void CBomb::UpdateResult(void)
{
	// 向きを反映
	D3DXVECTOR3 vecMove = SetRotation(static_cast<CResult*>(CManager::GetScene())->GetBasePlayer());

	// 速度変更
	m_fSpeedCounter += SPEED_CHANGER;
	m_fSpeedCounter = AngleNormalize(m_fSpeedCounter);
	m_fSpeed = sinf(m_fSpeedCounter) * SPEED;	// sin曲線で速度を変化させる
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
