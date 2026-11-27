//========================================================
// 
// player管理処理[baseplayer.h]
// Author : Kajino Hiyori _Create2026/09/23
//
//========================================================
//=============================
// インクルードファイル
//=============================
#include "playermanager.h"
#include "leftplayer.h"
#include "rightplayer.h"
#include "baseplayer.h"
#include "triangle.h"
#include "scene.h"
#include "title.h"
#include "tutorial.h"
#include "game.h"
#include "result.h"
#include "ranking.h"
#include "credit.h"
#include "manager.h"
#include "debugproc.h"

//=============================
// マクロ定義
//=============================
#define ENABLE_VERTICAL	// 垂線との距離を利用
#undef	ENABLE_VERTICAL	// ENABLE_VERTICALを無効化[線分の判定を利用]
#define BASE_LINE		(350.0f)	// Bplayerとの衝突判定

//=============================
// コンストラクタ
//=============================
CPlayerManager::CPlayerManager(CObject::PRIORITY priority) : CObject(priority)
{
	m_posLeft = INIT_D3DVEC3;
	m_posRight = INIT_D3DVEC3;
	m_posBase = INIT_D3DVEC3;
}

//=============================
// デストラクタ
//=============================
CPlayerManager::~CPlayerManager()
{

}

//=============================
// 生成処理
//=============================
CPlayerManager* CPlayerManager::Create(void)
{
	CPlayerManager* pPlayerManager = NULL;	// オブジェクトへのポインタを用意
	if (pPlayerManager == NULL)
	{ // NULLが設定できている場合
		pPlayerManager = new CPlayerManager;
		if (pPlayerManager != NULL)
		{ // インスタンス生成に成功した場合
			// 初期化処理
			pPlayerManager->Init();

			// 種類設定
			pPlayerManager->SetType(TYPE_PLAYERMANAGER);

			return pPlayerManager;
		}
	}
	// インスタンス生成に失敗
	return NULL;
}

//=============================
// 初期化処理
//=============================
HRESULT CPlayerManager::Init(void)
{
	return S_OK;
}

//=============================
// 終了処理
//=============================
void CPlayerManager::Uninit(void)
{

}

//=============================
// 更新処理
//=============================
void CPlayerManager::Update(void)
{
	switch (CManager::GetMode())
	{
	case CScene::MODE_TUTORIAL:	// チュートリアル中
		// チュートリアル処理
		UpdateTutorial(static_cast<CTutorial*>(CManager::GetScene())->GetLeftPlayer(),
			static_cast<CTutorial*>(CManager::GetScene())->GetRightPlayer(),
			static_cast<CTutorial*>(CManager::GetScene())->GetBasePlayer(),
			static_cast<CTutorial*>(CManager::GetScene())->GetTriangle());
		break;

	case CScene::MODE_GAME:	// ゲーム中
		// ゲーム処理
		UpdateGame(static_cast<CGame*>(CManager::GetScene())->GetLeftPlayer(), 
			static_cast<CGame*>(CManager::GetScene())->GetRightPlayer(), 
			static_cast<CGame*>(CManager::GetScene())->GetBasePlayer(),
			static_cast<CGame*>(CManager::GetScene())->GetTriangle());
		break;
	}
}

//=============================
// 描画処理
//=============================
void CPlayerManager::Draw(void)
{

}

//=============================
// チュートリアル処理
//=============================
void CPlayerManager::UpdateTutorial(CLeftPlayer* pLeftPlayer, CRightPlayer* pRightPlayer, CBasePlayer* pBasePlayer, CTriangle* pTriangle)
{
	if (pBasePlayer == NULL)
	{
		return;
	}

	// プレイヤー交差処理
	CrossPlayer(pLeftPlayer, pRightPlayer, pBasePlayer);

	// Bplayerとの交差処理
	CrossBase(pLeftPlayer, pRightPlayer, pBasePlayer, pTriangle);

	// 左右判定
	PositionConfirmation(pLeftPlayer, pRightPlayer, pBasePlayer, pTriangle);

	// 基準位置の設定
	SetDefaultPosition(pLeftPlayer, pRightPlayer, pBasePlayer);
}

//=============================
// ゲーム処理
//=============================
void CPlayerManager::UpdateGame(CLeftPlayer* pLeftPlayer, CRightPlayer* pRightPlayer, CBasePlayer* pBasePlayer, CTriangle* pTriangle)
{
	if (pBasePlayer == NULL)
	{
		return;
	}

	// プレイヤー交差処理
	CrossPlayer(pLeftPlayer, pRightPlayer, pBasePlayer);

	// Bplayerとの交差処理
	CrossBase(pLeftPlayer, pRightPlayer, pBasePlayer, pTriangle);

	// 左右判定
	PositionConfirmation(pLeftPlayer, pRightPlayer, pBasePlayer, pTriangle);

	// 基準位置の設定
	SetDefaultPosition(pLeftPlayer, pRightPlayer, pBasePlayer);
}

//=============================
// プレイヤー交差処理
//=============================
void CPlayerManager::CrossPlayer(CLeftPlayer* pLeftPlayer, CRightPlayer* pRightPlayer, CBasePlayer* pBasePlayer)
{
	D3DXVECTOR3 posLeft = pLeftPlayer->GetPosition();
	D3DXVECTOR3 posRight = pRightPlayer->GetPosition();
	D3DXVECTOR3 posBase = pBasePlayer->GetPosition();
	D3DXVECTOR3 vecLine = posRight - posLeft;
	D3DXVECTOR3 vecToPos = posBase - posLeft;
	if (sqrtf((vecLine.z * vecToPos.x) - (vecLine.x * vecToPos.z)) < CROSS_LENGTH 
		&& pLeftPlayer->GetKnockBack() == false 
		&& pRightPlayer->GetKnockBack() == false)
	{ // 交差
		// Lplayerの情報更新
		D3DXVECTOR3 moveLeft = pLeftPlayer->GetMove();
		moveLeft.x *= ENABLE_KNOCKBACK_SPEED;
		moveLeft.y = ENABLE_KNOCKBACK_JUMP;
		moveLeft.z *= ENABLE_KNOCKBACK_SPEED;
		pLeftPlayer->SetKnockBack(true);
		pLeftPlayer->SetJump(true);
		pLeftPlayer->SetMove(moveLeft);

		// Rplayerの情報更新
		D3DXVECTOR3 moveRight = pRightPlayer->GetMove();
		moveRight.x *= ENABLE_KNOCKBACK_SPEED;
		moveRight.y = ENABLE_KNOCKBACK_JUMP;
		moveRight.z *= ENABLE_KNOCKBACK_SPEED;
		pRightPlayer->SetKnockBack(true);
		pRightPlayer->SetJump(true);
		pRightPlayer->SetMove(moveRight);

#ifdef ENEBLE_SWITCHING
		// 攻撃切り替え処理
		pLeftPlayer->SwitchingType();
		pRightPlayer->SwitchingType();
#endif // ENEBLE_SWITCHING
	}
}

//=============================
// Bplayerとの交差処理
//=============================
void CPlayerManager::CrossBase(CLeftPlayer* pLeftPlayer, CRightPlayer* pRightPlayer, CBasePlayer* pBasePlayer, CTriangle* pTriangle)
{
#ifdef ENABLE_VERTICAL	// 垂線判定
	D3DXVECTOR3 posCenter = pTriangle->GetVertical();	// LRの中点を取得
	D3DXVECTOR3 posBase = pBasePlayer->GetPosition();	// Bplayerの位置
	float fDistance = sqrtf(((posCenter.x - posBase.x) * (posCenter.x - posBase.x)) + ((posCenter.z - posBase.z) * (posCenter.z - posBase.z)));
	CManager::GetDebugProc()->Print("CrossBase %f  ", fDistance);
	if (fDistance <= CROSS_LENGTH
		&& pLeftPlayer->GetKnockBack() == false && pRightPlayer->GetKnockBack() == false)
	{
		// Lplayerの情報更新
		D3DXVECTOR3 moveLeft = pLeftPlayer->GetMove();
		moveLeft.x *= ENABLE_KNOCKBACK_SPEED;
		moveLeft.y = ENABLE_KNOCKBACK_JUMP;
		moveLeft.z *= ENABLE_KNOCKBACK_SPEED;
		pLeftPlayer->SetKnockBack(true);
		pLeftPlayer->SetJump(true);
		pLeftPlayer->SetMove(moveLeft);

		// Rplayerの情報更新
		D3DXVECTOR3 moveRight = pRightPlayer->GetMove();
		moveRight.x *= ENABLE_KNOCKBACK_SPEED;
		moveRight.y = ENABLE_KNOCKBACK_JUMP;
		moveRight.z *= ENABLE_KNOCKBACK_SPEED;
		pRightPlayer->SetKnockBack(true);
		pRightPlayer->SetJump(true);
		pRightPlayer->SetMove(moveRight);

#ifdef ENEBLE_SWITCHING
		// 攻撃切り替え処理
		pLeftPlayer->SwitchingType();
		pRightPlayer->SwitchingType();
#endif // ENEBLE_SWITCHING
	}
#else	// 線分判定
	D3DXVECTOR3 posLeft = pLeftPlayer->GetPosition();	// Lplayerの位置
	D3DXVECTOR3 posRight = pRightPlayer->GetPosition();	// Rplayerの位置
	D3DXVECTOR3 posBase = pBasePlayer->GetPosition();	// Bplayerの位置	
	D3DXVECTOR3 vecLine = posLeft - posRight;	// ベースに対する境界線ベクトル
	D3DXVECTOR3 vecToPos = posLeft - posBase;	// ベースに対するベクトル
	CManager::GetDebugProc()->Print("CrossBase %f", sqrtf((vecLine.z * vecToPos.x) - (vecLine.x * vecToPos.z)));
	if (sqrtf((vecLine.z * vecToPos.x) - (vecLine.x * vecToPos.z)) < BASE_LINE)
	{
		// 交差
	   // Lplayerの情報更新
		D3DXVECTOR3 moveLeft = pLeftPlayer->GetMove();
		moveLeft.x *= ENABLE_KNOCKBACK_SPEED;
		moveLeft.y = ENABLE_KNOCKBACK_JUMP;
		moveLeft.z *= ENABLE_KNOCKBACK_SPEED;
		pLeftPlayer->SetKnockBack(true);
		pLeftPlayer->SetJump(true);
		pLeftPlayer->SetMove(moveLeft);

		// Rplayerの情報更新
		D3DXVECTOR3 moveRight = pRightPlayer->GetMove();
		moveRight.x *= ENABLE_KNOCKBACK_SPEED;
		moveRight.y = ENABLE_KNOCKBACK_JUMP;
		moveRight.z *= ENABLE_KNOCKBACK_SPEED;
		pRightPlayer->SetKnockBack(true);
		pRightPlayer->SetJump(true);
		pRightPlayer->SetMove(moveRight);

#ifdef ENEBLE_SWITCHING
		// 攻撃切り替え処理
		pLeftPlayer->SwitchingType();
		pRightPlayer->SwitchingType();
#endif // ENEBLE_SWITCHING
	}
#endif // ENABLE_VERTICAL
}

//=============================
// 左右判定
//=============================
void CPlayerManager::PositionConfirmation(CLeftPlayer* pLeftPlayer, CRightPlayer* pRightPlayer, CBasePlayer* pBasePlayer, CTriangle* pTriangle)
{
	D3DXVECTOR3 posLeft = pLeftPlayer->GetPosition();	// Lplayerの位置
	D3DXVECTOR3 posRight = pRightPlayer->GetPosition();	// Rplayerの位置
	D3DXVECTOR3 posBase = pBasePlayer->GetPosition();	// Bplayerの位置	
	D3DXVECTOR3 vecBaseLine = posRight - posLeft;	// ベースに対する境界線ベクトル
	D3DXVECTOR3 vecToBase = posBase - posLeft;	// ベースに対するベクトル
	
	float f = (vecBaseLine.z * vecToBase.x) - (vecBaseLine.x * vecToBase.z);
	if ((vecBaseLine.z * vecToBase.x) - (vecBaseLine.x * vecToBase.z) > 0.0f)
	{
		CManager::GetDebugProc()->Print("true");
	}
	else if ((vecBaseLine.z * vecToBase.x) - (vecBaseLine.x * vecToBase.z) < 0.0f)
	{
		// Lplayerの情報更新
		D3DXVECTOR3 moveLeft = INIT_D3DVEC3;
		pLeftPlayer->SetKnockBack(true);
		pLeftPlayer->SetJump(true);
		pLeftPlayer->SetMove(moveLeft);

		// Rplayerの情報更新
		D3DXVECTOR3 moveRight = INIT_D3DVEC3;
		pRightPlayer->SetKnockBack(true);
		pRightPlayer->SetJump(true);
		pRightPlayer->SetMove(moveRight);

#ifdef ENEBLE_SWITCHING
		// 攻撃切り替え処理
		pLeftPlayer->SwitchingType();
		pRightPlayer->SwitchingType();
#endif // ENEBLE_SWITCHING
	}
}

//=============================
// 基準位置の設定
//=============================
void CPlayerManager::SetDefaultPosition(CLeftPlayer* pLeftPlayer, CRightPlayer* pRightPlayer, CBasePlayer* pBasePlayer)
{
	D3DXVECTOR3 posLeft = pLeftPlayer->GetPosition();
	D3DXVECTOR3 posRight = pRightPlayer->GetPosition();
	D3DXVECTOR3 posBase = pBasePlayer->GetPosition();
	D3DXVECTOR3 vecLine = posRight - posLeft;
	D3DXVECTOR3 vecToPos = posBase - posLeft;
	float fLength = sqrtf((vecLine.z * vecToPos.x) - (vecLine.x * vecToPos.z));
	CManager::GetDebugProc()->Print("SetDefaultPosition = %f\n", fLength);
	if (fLength >= CROSS_LENGTH)
	{
		m_posLeft = posLeft;
		m_posRight = posRight;
		m_posBase = posBase;
	}
	else
	{
		pLeftPlayer->SetPosition(m_posLeft);
		pRightPlayer->SetPosition(m_posRight);
		pBasePlayer->SetPosition(m_posBase);
	}
	CManager::GetDebugProc()->Print("m_posLeft = %f %f %f\n", m_posLeft.x, m_posLeft.y, m_posLeft.z);
	CManager::GetDebugProc()->Print("m_posRight = %f %f %f\n", m_posRight.x, m_posRight.y, m_posRight.z);
	vecLine = m_posRight - m_posLeft;
	vecToPos = m_posBase - m_posLeft;
	fLength = sqrtf((vecLine.z * vecToPos.x) - (vecLine.x * vecToPos.z));
	CManager::GetDebugProc()->Print("SetDefaultPosition = %f\n", fLength);
	if (fLength < CROSS_LENGTH)
	{
		float f = 10.0f;
		return;
	}
}