//========================================================
// 
// カメラ処理[camera.cpp]
// Author : Kajino Hiyori _Create2026/05/31
//
//========================================================
//=============================
// インクルードファイル
//=============================
#include "camera.h"
#include "input.h"
#include "manager.h"
#include "debugproc.h"
#include "renderer.h"
#include "leftplayer.h"
#include "rightplayer.h"
#include "baseplayer.h"
#include "triangle.h"
#include "scene.h"
#include "title.h"
#include "tutorial.h"
#include "game.h"
#include "result.h"
#include "credit.h"

//=============================
// マクロ定義
//=============================
#define ENEBLE_FOLLOW	// 追従
//#undef	ENEBLE_FOLLOW	// ENEBLE_FOLLOWを無効化
#define MAX_R			(350.0f)	// 注視点Yの制限
#define MAX_V			(1200.0f)	// 視点Yの制限
#define MOVE			(5.5f)		// 移動量
#define ROTATE			(0.005f)	// 回転量
#define DISTANCE		(1200.0f)	// 視点と注視点の距離
#define FORWARD			(50.0f)		// プレイヤーの少し前に注視点置く
#define CORRECTION		(0.05f)		// カメラの位置補正
#define CORRECTION_ROT	(0.035f)	// カメラの回り込み補正
#define SPEED			(1.0f)		// 停止カメラになる速度の基準
#define CAMERA_ROLL		(120)		// カメラの回り込み間隔
#define CAMERA_ROLL_MIN	(0)			// カメラの回り込み間隔(最小)
#define CAMERA_ROLL_MAX	(360)		// カメラの回り込み間隔(最大)
#define CAMERA_POS		(D3DXVECTOR3(0.0f, 900.0f, -DISTANCE))	// カメラの位置
#define DEFAULT			(D3DXVECTOR3(0.0f, 0.0f, 0.0f))			// デフォルトの座標値
#define VEC_U			(D3DXVECTOR3(0.0f, 1.0f, 0.0f))			// カメラの向き
#define CAMERA_LIMIT	(3600.0f)	// カメラ範囲制限
#define POSR_DISTANCE	(-500.0f)	// 対象と注視点の距離
#define TITLE_POSV		(D3DXVECTOR3(0.0f, 284.0f, -657.0f))	// タイトルの視点
#define TITLE_POSR		(D3DXVECTOR3(0.0f, 54.0f, 632.0f))	// タイトルの注視点
#define GAME_POSRY		(0.0f)	// ゲームの注視点Y
#define GAME_POSVY		(900.0f)	// ゲームの視点Y
#define ROTATE_CLEAR	(0.002f)		// クリアの回転量
#define DISTANCE_CLEAR	(630.0f)		// クリアのカメラ距離
#define CLEAR_POSV		(D3DXVECTOR3(0.0f, 350.0f, -DISTANCE_CLEAR))	// クリアの視点
#define CLEAR_POSR		(D3DXVECTOR3(0.0f, 150.0f, 0.0f))	// クリアの注視点
#define OVER_POSV		(D3DXVECTOR3(0.0f, 234.0f, -474.0f))	// タイトルの視点
#define OVER_POSR		(D3DXVECTOR3(0.0f, 58.0f, 31.0f))	// タイトルの注視点
#define CREDIT_POSV		(D3DXVECTOR3(0.0f, 284.0f, -833.0f))	// クレジットの視点
#define CREDIT_POSR		(D3DXVECTOR3(0.0f, 54.0f, 456.0f))		// クレジットの注視点

//=============================
// コンストラクタ
//=============================
CCamera::CCamera()
{
	m_posV = INIT_D3DVEC3;			// 視点
	m_posR = INIT_D3DVEC3;			// 注視点
	m_vecU = INIT_D3DVEC3;			// 上方向ベクトル
	m_rot = INIT_D3DVEC3;			// 向き
	m_posVDest = INIT_D3DVEC3;		// 目的の視点
	m_posRDest = INIT_D3DVEC3;		// 目的の注視点
	m_rotDest = INIT_D3DVEC3;		// 目的の向き
	m_nCntCameraRoll = 0;			// カメラの回り込み間隔を設定
	m_bCameraType = true;			// カメラの操作方法を管理[trueで追従カメラ、falseで操作カメラ]
}

//=============================
// デストラクタ
//=============================
CCamera::~CCamera()
{

}

//=============================
// 初期化処理
//=============================
HRESULT CCamera::Init(void)
{
	m_posV = CAMERA_POS;
	m_posR = DEFAULT;
	m_posVDest = DEFAULT;
	m_posRDest = DEFAULT;
	m_vecU = VEC_U;
	m_rot = DEFAULT;
	m_rotDest = DEFAULT;
	m_nCntCameraRoll = CAMERA_ROLL;
	m_bCameraType = true;

	return S_OK;
}

//=============================
// 終了処理
//=============================
void CCamera::Uninit(void)
{

}

//=============================
// 更新処理
//=============================
void CCamera::Update(void)
{
	// 入力情報の取得
	CInputKeyboard* pKeyboard = CManager::GetInputKeyboard();

	// シーン情報を取得
	CScene::MODE mode = CManager::GetMode();

	// シーンごとに処理を分割
	switch (mode)
	{
	case CScene::MODE_TITLE:	// タイトル

		break;

	case CScene::MODE_TUTORIAL:	// チュートリアル
		// チュートリアル処理
		UpdateTutorial();
		break;

	case CScene::MODE_GAME:		// ゲーム
		// ゲーム処理
		UpdateGame();
		break;

	case CScene::MODE_RESULT:	// リザルト
		UpdateResult();
		break;

	case CScene::MODE_CREDIT:	// クレジット

		break;
	}

	if (m_bCameraType == false)
	{ // カメラの管理(キーボード)
		UpdateOperate();
	}

	// デフォルトのカメラか操作カメラかを指定
#ifdef _DEBUG
	if (pKeyboard->GetTrigger(DIK_V) == true)
	{
		m_bCameraType = m_bCameraType ^ 1;
	}
#endif // _DEBUG

	// デバッグ表示
	CDebugProc* pDebugProc = CManager::GetDebugProc();
	pDebugProc->Print("posV : (%.2f, %.2f, %.2f)\n", m_posV.x, m_posV.y, m_posV.z);
	pDebugProc->Print("posR : (%.2f, %.2f, %.2f)\n", m_posR.x, m_posR.y, m_posR.z);
	pDebugProc->Print("rot  : (%.2f, %.2f, %.2f)\n", m_rot.x, m_rot.y, m_rot.z);
}

//=============================
// カメラの設定
//=============================
void CCamera::SetCamera(void)
{
	// デバイスの取得
	CRenderer* pRenderer = CManager::GetRenderer();
	LPDIRECT3DDEVICE9 pDevice = pRenderer->GetDevice();	// デバイスの取得

	// プロジェクションマトリックスの初期化
	D3DXMatrixIdentity(&m_mtxProjection);

#ifdef CAMERATYPE_ORTHO	// 投影方法
	// プロジェクションマトリックスの作成[左手座標系の平行投影]
	D3DXMatrixOrthoLH(&m_mtxProjection,
		(float)SCREEN_WIDTH,	// ビューボリュームの幅
		(float)SCREEN_HEIGHT,	// ビューボリュームの高さ
		CAMERA_CLOSEST,			// ビューボリュームの近平面までの距離
		CAMERA_FARTHEST);		// ビューボリュームの遠平面までの距離
#else
	// プロジェクションマトリックスの作成[左手座標系の透視投影]
	D3DXMatrixPerspectiveFovLH(&m_mtxProjection,
		D3DXToRadian(FOV_DEFAULT),					// 視野角
		(float)SCREEN_WIDTH / (float)SCREEN_HEIGHT,	// アスペクト比
		CAMERA_CLOSEST,								// カメラから描画できる距離(カメラに近い場合)
		CAMERA_FARTHEST);							// カメラから描画できる距離(カメラから離れている場合)
#endif

	// プロジェクションマトリックスの設定
	pDevice->SetTransform(D3DTS_PROJECTION, &m_mtxProjection);

	// ビューマトリックスの初期化
	D3DXMatrixIdentity(&m_mtxView);

	// ビューマトリックスを作成
	D3DXMatrixLookAtLH(&m_mtxView,
						&m_posV,		// 視点
						&m_posR,		// 注視点
						&m_vecU);	// 上方向ベクトル

	// ビューマトリックスの設定
	pDevice->SetTransform(D3DTS_VIEW, &m_mtxView);
}

//=============================
// チュートリアル処理
//=============================
void CCamera::UpdateTutorial(void)
{
	// シーン情報を取得
	CScene* pScene = CManager::GetScene();
	CTutorial* pTutorial = static_cast<CTutorial*>(pScene);

	if (pTutorial->GetState() == CGame::STATE_CLEAR || pTutorial->GetState() == CGame::STATE_LOSER)
	{ // 終了状態で早期リターン
		return;
	}

	// プレイヤーの情報取得
	CLeftPlayer* pLeftPlayer = pTutorial->GetLeftPlayer();		// Lプレイヤー
	CRightPlayer* pRightPlayer = pTutorial->GetRightPlayer();	// Rプレイヤー
	CBasePlayer* pBasePlayer = pTutorial->GetBasePlayer();		// ベースプレイヤー
	if (pLeftPlayer == NULL || pRightPlayer == NULL || pBasePlayer == NULL)
	{
		return;
	}

	D3DXVECTOR3 posLeft = pLeftPlayer->GetPosition();	// Lプレイヤーの位置
	D3DXVECTOR3 posRight = pRightPlayer->GetPosition();	// Rプレイヤーの位置
	D3DXVECTOR3 posBase = pBasePlayer->GetPosition();	// ベースプレイヤーの位置
	D3DXVECTOR3 rotBase = pBasePlayer->GetRotation();	// ベースプレイヤーの角度

	// カメラの管理(追従)====================================================
	CTriangle* pTriangle = pTutorial->GetTriangle();

	if (m_bCameraType == true)
	{ // 自動追尾カメラ
		// 目的の注視点を設定
#ifdef ENABLE_MAPEDITER
		m_posRDest = posLeft;
#else
		// 三角形の重心がカメラのDestにあたる
		D3DXVECTOR3 posCentroid = INIT_D3DVEC3;	// 重心の座標
		posCentroid.x = (posLeft.x + posRight.x + posBase.x) / 3.0f;
		posCentroid.z = (posLeft.z + posRight.z + posBase.z) / 3.0f;
		float fAngle = atan2f(posCentroid.x, posCentroid.z);
		m_posRDest.x = sinf(rotBase.y) * POSR_DISTANCE + posBase.x;
		m_posRDest.z = cosf(rotBase.y) * POSR_DISTANCE + posBase.z;
#endif // ENABLE_MAPEDITER

		// 常にBplayerの角度に合わせる
		m_rot.y = AngleNormalize(rotBase.y - D3DX_PI);

		CDebugProc* pDebug = CManager::GetDebugProc();
		pDebug->Print("rotDest.y %f\n", m_rotDest.y);

		// 目的の注視点を設定
		m_posRDest.x -= sinf(m_rot.y) * FORWARD;
		m_posRDest.z -= cosf(m_rot.y) * FORWARD;

		// 視点情報更新
		m_posR.x += (m_posRDest.x - m_posR.x) * CORRECTION_ROT;
		m_posR.z += (m_posRDest.z - m_posR.z) * CORRECTION_ROT;
		m_posV.x = m_posR.x - sinf(m_rot.y) * DISTANCE;
		m_posV.z = m_posR.z - cosf(m_rot.y) * DISTANCE;

		// カメラの位置範囲制限
		if (m_posV.x < -CAMERA_LIMIT)
		{
			m_posV.x = -CAMERA_LIMIT;
		}
		else if (m_posV.x > CAMERA_LIMIT)
		{
			m_posV.x = CAMERA_LIMIT;
		}
		if (m_posV.z < -CAMERA_LIMIT)
		{
			m_posV.z = -CAMERA_LIMIT;
		}
		else if (m_posV.z > CAMERA_LIMIT)
		{
			m_posV.z = CAMERA_LIMIT;
		}
	}
}

//=============================
// ゲーム処理
//=============================
void CCamera::UpdateGame(void)
{
	// シーン情報を取得
	CScene* pScene = CManager::GetScene();
	CGame* pGame = static_cast<CGame*>(pScene);

	if (pGame->GetState() == CGame::STATE_CLEAR || pGame->GetState() == CGame::STATE_LOSER || pGame->GetEneblePause() == true)
	{ // 終了状態で早期リターン
		return;
	}

	// プレイヤーの情報取得
	CLeftPlayer* pLeftPlayer = pGame->GetLeftPlayer();		// Lプレイヤー
	CRightPlayer* pRightPlayer = pGame->GetRightPlayer();	// Rプレイヤー
	CBasePlayer* pBasePlayer = pGame->GetBasePlayer();		// ベースプレイヤー
	if (pLeftPlayer == NULL || pRightPlayer == NULL || pBasePlayer == NULL)
	{
		return;
	}

	D3DXVECTOR3 posLeft = pLeftPlayer->GetPosition();	// Lプレイヤーの位置
	D3DXVECTOR3 posRight = pRightPlayer->GetPosition();	// Rプレイヤーの位置
	D3DXVECTOR3 posBase = pBasePlayer->GetPosition();	// ベースプレイヤーの位置
	D3DXVECTOR3 rotBase = pBasePlayer->GetRotation();	// ベースプレイヤーの角度

	// カメラの管理(追従)====================================================
	CTriangle* pTriangle = pGame->GetTriangle();

	if (m_bCameraType == true)
	{ // 自動追尾カメラ
		// 目的の注視点を設定
#ifdef ENABLE_MAPEDITER
		m_posRDest = posLeft;
#else
		// 三角形の重心がカメラのDestにあたる
		D3DXVECTOR3 posCentroid = INIT_D3DVEC3;	// 重心の座標
		posCentroid.x = (posLeft.x + posRight.x + posBase.x) / 3.0f;
		posCentroid.z = (posLeft.z + posRight.z + posBase.z) / 3.0f;
		float fAngle = atan2f(posCentroid.x, posCentroid.z);
		m_posRDest.x = sinf(rotBase.y) * POSR_DISTANCE + posBase.x;
		m_posRDest.z = cosf(rotBase.y) * POSR_DISTANCE + posBase.z;
#endif // ENABLE_MAPEDITER

		// 常にBplayerの角度に合わせる
		m_rot.y = AngleNormalize(rotBase.y - D3DX_PI);

		CDebugProc* pDebug = CManager::GetDebugProc();
		pDebug->Print("rotDest.y %f\n", m_rotDest.y);

		// 目的の注視点を設定
		m_posRDest.x -= sinf(m_rot.y) * FORWARD;
		m_posRDest.z -= cosf(m_rot.y) * FORWARD;

		// 視点情報更新
		m_posR.x += (m_posRDest.x - m_posR.x) * CORRECTION_ROT;
		m_posR.z += (m_posRDest.z - m_posR.z) * CORRECTION_ROT;
		m_posV.x = m_posR.x - sinf(m_rot.y) * DISTANCE;
		m_posV.z = m_posR.z - cosf(m_rot.y) * DISTANCE;

		// カメラの位置範囲制限
		if (m_posV.x < -CAMERA_LIMIT)
		{
			m_posV.x = -CAMERA_LIMIT;
		}
		else if (m_posV.x > CAMERA_LIMIT)
		{
			m_posV.x = CAMERA_LIMIT;
		}
		if (m_posV.z < -CAMERA_LIMIT)
		{
			m_posV.z = -CAMERA_LIMIT;
		}
		else if (m_posV.z > CAMERA_LIMIT)
		{
			m_posV.z = CAMERA_LIMIT;
		}
	}
}

//=============================
// リザルト処理
//=============================
void CCamera::UpdateResult(void)
{
	if (static_cast<CResult*>(CManager::GetScene())->GetClear() == true && m_bCameraType == true)
	{
		// プレイヤーの周りをカメラが旋回
		m_rotDest.y -= ROTATE_CLEAR;
		m_rotDest.y = AngleNormalize(m_rotDest.y);

		// 角度の更新
		float fRotDiff = m_rotDest.y - m_rot.y;
		fRotDiff = AngleNormalize(fRotDiff);
		m_rot.y += fRotDiff * 0.1f;
		m_rot.y = AngleNormalize(m_rot.y);

		// 視点の更新
		m_posV.x = m_posR.x - sinf(m_rot.y) * DISTANCE_CLEAR;
		m_posV.z = m_posR.z - cosf(m_rot.y) * DISTANCE_CLEAR;
	}
}

//=============================
// シーンごとのカメラ初期位置
//=============================
void CCamera::SetCamera(CScene* pScene)
{
	switch (pScene->GetMode())
	{
	case CScene::MODE_TITLE:	// タイトル
		SetTitle();
		break;

	case CScene::MODE_TUTORIAL:	// チュートリアル
		SetTutorial();
		break;

	case CScene::MODE_GAME:	// ゲーム
		SetGame();
		break;

	case CScene::MODE_RESULT:	// リザルト
		SetResult(pScene);
		break;

	case CScene::MODE_RANKING:	// ランキング
		SetRanking();
		break;

	case CScene::MODE_CREDIT:	// クレジット
		SetCredit();
		break;
	}
	m_rot = INIT_D3DVEC3;
	m_rotDest = INIT_D3DVEC3;
}

//=============================
// タイトルカメラ初期位置
//=============================
void CCamera::SetTitle(void)
{
	// 位置を設定
	m_posV = TITLE_POSV;
	m_posVDest = TITLE_POSV;
	m_posR = TITLE_POSR;
	m_posRDest = TITLE_POSR;
}

//=============================
// クレジットカメラ初期位置
//=============================
void CCamera::SetCredit(void)
{
	// 位置を設定
	m_posV = CREDIT_POSV;
	m_posVDest = CREDIT_POSV;
	m_posR = CREDIT_POSR;
	m_posRDest = CREDIT_POSR;
}

//=============================
// チュートリアルカメラ初期位置
//=============================
void CCamera::SetTutorial(void)
{
	CTutorial* pTutorial = static_cast<CTutorial*>(CManager::GetScene());

	// プレイヤーの情報取得
	CLeftPlayer* pLeftPlayer = pTutorial->GetLeftPlayer();		// Lプレイヤー
	CRightPlayer* pRightPlayer = pTutorial->GetRightPlayer();	// Rプレイヤー
	CBasePlayer* pBasePlayer = pTutorial->GetBasePlayer();		// ベースプレイヤー
	if (pLeftPlayer == NULL || pRightPlayer == NULL || pBasePlayer == NULL)
	{
		return;
	}

	D3DXVECTOR3 posCentroid = INIT_D3DVEC3;	// 重心の座標
	D3DXVECTOR3 posLeft = INIT_D3DVEC3;
	D3DXVECTOR3 posRight = INIT_D3DVEC3;
	D3DXVECTOR3 posBase = INIT_D3DVEC3;
	D3DXVECTOR3 rotBase = INIT_D3DVEC3;
	float fAngle = 0.0f;	// 角度

	// プレイヤーの情報取得
	posLeft = pLeftPlayer->GetPosition();	// Lプレイヤーの位置
	posRight = pRightPlayer->GetPosition();	// Rプレイヤーの位置
	posBase = pBasePlayer->GetPosition();	// ベースプレイヤーの位置
	rotBase = pBasePlayer->GetRotation();	// ベースプレイヤーの角度

	// カメラの管理(追従)====================================================
	// 三角形の重心がカメラのDestにあたる
	posCentroid = INIT_D3DVEC3;	// 重心の座標
	posCentroid.x = (posLeft.x + posRight.x + posBase.x) / 3.0f;
	posCentroid.z = (posLeft.z + posRight.z + posBase.z) / 3.0f;
	fAngle = atan2f(posCentroid.x, posCentroid.z);
	m_posR.x = sinf(rotBase.y) * POSR_DISTANCE + posBase.x;
	m_posR.y = GAME_POSRY;
	m_posR.z = cosf(rotBase.y) * POSR_DISTANCE + posBase.z;
	m_posRDest = m_posR;
	m_posV.x = m_posR.x - sinf(m_rot.y) * DISTANCE;
	m_posV.y = GAME_POSVY;
	m_posV.z = m_posR.z - cosf(m_rot.y) * DISTANCE;
	m_posVDest = m_posV;
}

//=============================
// ゲームカメラ初期位置
//=============================
void CCamera::SetGame(void)
{
	CGame* pGame = static_cast<CGame*>(CManager::GetScene());

	// プレイヤーの情報取得
	CLeftPlayer* pLeftPlayer = pGame->GetLeftPlayer();		// Lプレイヤー
	CRightPlayer* pRightPlayer = pGame->GetRightPlayer();	// Rプレイヤー
	CBasePlayer* pBasePlayer = pGame->GetBasePlayer();		// ベースプレイヤー
	if (pLeftPlayer == NULL || pRightPlayer == NULL || pBasePlayer == NULL)
	{
		return;
	}

	D3DXVECTOR3 posCentroid = INIT_D3DVEC3;	// 重心の座標
	D3DXVECTOR3 posLeft = INIT_D3DVEC3;
	D3DXVECTOR3 posRight = INIT_D3DVEC3;
	D3DXVECTOR3 posBase = INIT_D3DVEC3;
	D3DXVECTOR3 rotBase = INIT_D3DVEC3;
	float fAngle = 0.0f;	// 角度

	// プレイヤーの情報取得
	posLeft = pLeftPlayer->GetPosition();	// Lプレイヤーの位置
	posRight = pRightPlayer->GetPosition();	// Rプレイヤーの位置
	posBase = pBasePlayer->GetPosition();	// ベースプレイヤーの位置
	rotBase = pBasePlayer->GetRotation();	// ベースプレイヤーの角度

	// カメラの管理(追従)====================================================
	// 三角形の重心がカメラのDestにあたる
	posCentroid = INIT_D3DVEC3;	// 重心の座標
	posCentroid.x = (posLeft.x + posRight.x + posBase.x) / 3.0f;
	posCentroid.z = (posLeft.z + posRight.z + posBase.z) / 3.0f;
	fAngle = atan2f(posCentroid.x, posCentroid.z);
	m_posR.x = sinf(rotBase.y) * POSR_DISTANCE + posBase.x;
	m_posR.y = GAME_POSRY;
	m_posR.z = cosf(rotBase.y) * POSR_DISTANCE + posBase.z;
	m_posRDest = m_posR;
	m_posV.x = m_posR.x - sinf(m_rot.y) * DISTANCE;
	m_posV.y = GAME_POSVY;
	m_posV.z = m_posR.z - cosf(m_rot.y) * DISTANCE;
	m_posVDest = m_posV;
}

//=============================
// リザルトカメラ初期位置
//=============================
void CCamera::SetResult(CScene* pScene)
{
	if (static_cast<CResult*>(pScene)->GetClear() == true)
	{
		// 位置を設定
		m_posV = CLEAR_POSV;
		m_posVDest = CLEAR_POSV;
		m_posR = CLEAR_POSR;
		m_posRDest = CLEAR_POSR;
	}
	else
	{
		// 位置を設定
		m_posV = OVER_POSV;
		m_posVDest = OVER_POSV;
		m_posR = OVER_POSR;
		m_posRDest = OVER_POSR;
	}
}

//=============================
// ランキングカメラ初期位置
//=============================
void CCamera::SetRanking(void)
{
	// 位置を設定
	m_posV = TITLE_POSV;
	m_posVDest = TITLE_POSV;
	m_posR = TITLE_POSR;
	m_posRDest = TITLE_POSR;
}

//=============================
// 操作カメラの更新処理
//=============================
void CCamera::UpdateOperate(void)
{
	CInputKeyboard* pKeyboard = CManager::GetInputKeyboard();

	// 平行移動
	if (pKeyboard->GetPress(DIK_LEFTARROW) == true)	// 右に移動
	{
		if (pKeyboard->GetPress(DIK_UPARROW) == true)	// 奥に移動
		{
			m_posV.x -= cosf(m_rot.y + D3DX_PI / 4) * MOVE;
			m_posV.z += sinf(m_rot.y + D3DX_PI / 4) * MOVE;

			m_posR.x -= cosf(m_rot.y + D3DX_PI / 4) * MOVE;
			m_posR.z += sinf(m_rot.y + D3DX_PI / 4) * MOVE;
		}
		else if (pKeyboard->GetPress(DIK_DOWNARROW) == true)	// 手前に移動
		{
			m_posV.x -= cosf(m_rot.y - D3DX_PI / 4) * MOVE;
			m_posV.z += sinf(m_rot.y - D3DX_PI / 4) * MOVE;

			m_posR.x -= cosf(m_rot.y - D3DX_PI / 4) * MOVE;
			m_posR.z += sinf(m_rot.y - D3DX_PI / 4) * MOVE;
		}
		else
		{
			m_posV.x -= cosf(m_rot.y) * MOVE;
			m_posV.z += sinf(m_rot.y) * MOVE;

			m_posR.x -= cosf(m_rot.y) * MOVE;
			m_posR.z += sinf(m_rot.y) * MOVE;
		}
	}
	else if (pKeyboard->GetPress(DIK_RIGHTARROW) == true)	// 左に移動
	{
		if (pKeyboard->GetPress(DIK_UPARROW) == true)	// 奥に移動
		{
			m_posV.x += cosf(m_rot.y - D3DX_PI / 4) * MOVE;
			m_posV.z -= sinf(m_rot.y - D3DX_PI / 4) * MOVE;

			m_posR.x += cosf(m_rot.y - D3DX_PI / 4) * MOVE;
			m_posR.z -= sinf(m_rot.y - D3DX_PI / 4) * MOVE;
		}
		else if (pKeyboard->GetPress(DIK_DOWNARROW) == true)	// 手前に移動
		{
			m_posV.x += cosf(m_rot.y + D3DX_PI / 4) * MOVE;
			m_posV.z -= sinf(m_rot.y + D3DX_PI / 4) * MOVE;

			m_posR.x += cosf(m_rot.y + D3DX_PI / 4) * MOVE;
			m_posR.z -= sinf(m_rot.y + D3DX_PI / 4) * MOVE;
		}
		else
		{
			m_posV.x += cosf(m_rot.y) * MOVE;
			m_posV.z -= sinf(m_rot.y) * MOVE;

			m_posR.x += cosf(m_rot.y) * MOVE;
			m_posR.z -= sinf(m_rot.y) * MOVE;
		}
	}
	else if (pKeyboard->GetPress(DIK_UPARROW) == true)	// 奥に移動
	{
		m_posV.x += sinf(m_rot.y) * MOVE;
		m_posV.z += cosf(m_rot.y) * MOVE;

		m_posR.x += sinf(m_rot.y) * MOVE;
		m_posR.z += cosf(m_rot.y) * MOVE;
	}
	else if (pKeyboard->GetPress(DIK_DOWNARROW) == true)	// 手前に移動
	{
		m_posV.x -= sinf(m_rot.y) * MOVE;
		m_posV.z -= cosf(m_rot.y) * MOVE;

		m_posR.x -= sinf(m_rot.y) * MOVE;
		m_posR.z -= cosf(m_rot.y) * MOVE;
	}

	// 注視点を中心としたカメラ移動
	if (pKeyboard->GetPress(DIK_Z) == true)	// 時計回り
	{
		m_rot.y += ROTATE;
		if (m_rot.y > D3DX_PI)
		{
			m_rot.y -= D3DX_PI * 2;
		}
		if (m_rot.y < -D3DX_PI)
		{
			m_rot.y += D3DX_PI * 2;
		}
		m_posV.x = m_posR.x - sinf(m_rot.y) * DISTANCE;
		m_posV.z = m_posR.z - cosf(m_rot.y) * DISTANCE;
	}
	else if (pKeyboard->GetPress(DIK_C) == true)	// 反時計回り
	{
		m_rot.y -= ROTATE;
		if (m_rot.y > D3DX_PI)
		{
			m_rot.y -= D3DX_PI * 2;
		}
		if (m_rot.y < -D3DX_PI)
		{
			m_rot.y += D3DX_PI * 2;
		}
		m_posV.x = m_posR.x - sinf(m_rot.y) * DISTANCE;
		m_posV.z = m_posR.z - cosf(m_rot.y) * DISTANCE;
	}
	if (pKeyboard->GetPress(DIK_Y) == true)	// 上昇
	{
		m_posV.y += ROTATE * DISTANCE;
		if (m_posV.y >= MAX_V)
		{
			m_posV.y = MAX_V;
		}
	}
	else if (pKeyboard->GetPress(DIK_N) == true)	// 下降
	{
		m_posV.y -= ROTATE * DISTANCE;
		m_posV.y -= ROTATE * DISTANCE;
		if (m_posV.y <= 0)
		{
			m_posV.y = 0;
		}
	}

	// 視点の起点としたカメラ移動(首振り)
	if (pKeyboard->GetPress(DIK_E) == true)
	{
		m_rot.y += ROTATE;
		if (m_rot.y > D3DX_PI)
		{
			m_rot.y -= D3DX_PI * 2;
		}
		if (m_rot.y < -D3DX_PI)
		{
			m_rot.y += D3DX_PI * 2;
		}
		m_posR.x = m_posV.x + sinf(m_rot.y) * DISTANCE;
		m_posR.z = m_posV.z + cosf(m_rot.y) * DISTANCE;
		}
	else if (pKeyboard->GetPress(DIK_Q) == true)
	{
		m_rot.y -= ROTATE;
		if (m_rot.y > D3DX_PI)
		{
			m_rot.y -= D3DX_PI * 2;
		}
		if (m_rot.y < -D3DX_PI)
		{
			m_rot.y += D3DX_PI * 2;
		}
		m_posR.x = m_posV.x + sinf(m_rot.y) * DISTANCE;
		m_posR.z = m_posV.z + cosf(m_rot.y) * DISTANCE;
	}
	if (pKeyboard->GetPress(DIK_T) == true)	// アオリ
	{
		m_posR.y += ROTATE * DISTANCE;
		if (m_posR.y >= MAX_R)
		{
			m_posR.y = MAX_R;
		}
	}
	else if (pKeyboard->GetPress(DIK_B) == true)	// フカン
	{
		m_posR.y -= ROTATE * DISTANCE;
		if (m_posR.y <= -MAX_R)
		{
			m_posR.y = -MAX_R;
		}
	}
}