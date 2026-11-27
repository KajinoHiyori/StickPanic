//========================================================
// 
// 三角形縁処理[triangleframe.cpp]
// Author : Kajino Hiyori _Create2026/08/04
//
//========================================================
//=============================
// インクルードファイル
//=============================
#include "tutorial.h"
#include "triangleframe.h"
#include "polygon3D.h"
#include "polygonField.h"
#include "manager.h"
#include "renderer.h"
#include "leftplayer.h"
#include "rightplayer.h"
#include "baseplayer.h"
#include "camera.h"
#include "effect.h"
#include "input.h"
#include "debugproc.h"
#include "texture.h"

//=============================
// マクロ定義
//=============================
#define EDGE_SIZE		(6.0f)							// 辺の太さ
#define EDGE_HEIGHT		(55.0f)							// 高度変更
#define NORMAL			(D3DXVECTOR3(0.0f, 1.0f, 0.0f))	// 基本の法線
#define EDGESTATE_FRAME	(SWITCHING_INTERVAL)			// 点滅フレーム
#define EDGE_INTERVAL	(5)								// 点滅切り替え間隔
#define WALLSTATE_FRAME	(10)							// 壁管理フレーム
#define WALL_ALPHA		(0.5f)							// 壁演出のフレーム
#define TEXTURE_NAME	("data\\TEXTURE\\wall.png")		// テクスチャ名

//=============================
// 静的メンバ変数宣言
//=============================

//=============================
// コンストラクタ
//=============================
CTriangleFrame::CTriangleFrame(CObject::PRIORITY priority) : CObject(priority)
{
	// 値の初期化
	m_pVtxBuffEdge = NULL;
	m_pVtxBuffWall = NULL;
	m_edgeState = EDGESTATE_NONE;
	m_edgecol = COLOR_BLACK;	
	m_nEdgeCounter = 0;		
	m_wallState = WALLSTATE_NONE;
	m_wallcol = COLOR_GREENENEMY;
	m_fWallHeight = 0.0f;
	m_fWallHeightDest = 0.0f;
	m_nWallCounter = 0;
	m_nTextureIdx = -1;
}

//=============================
// デストラクタ
//=============================
CTriangleFrame::~CTriangleFrame()
{

}

//=============================
// 生成処理
//=============================
CTriangleFrame* CTriangleFrame::Create(D3DXVECTOR3 posLeft, D3DXVECTOR3 posRight, D3DXVECTOR3 posBase)
{
	CTriangleFrame* pTriangleFrame = NULL;
	if (pTriangleFrame == NULL)
	{ // NULLが設定できている場合
		pTriangleFrame = new CTriangleFrame;
		if (pTriangleFrame != NULL)
		{ // インスタンス生成に成功した場合
			// 初期化処理
			pTriangleFrame->Init(posLeft, posRight, posBase);

			// 種類設定
			pTriangleFrame->SetType(TYPE_TUTORIALUI);

			return pTriangleFrame;
		}
	}
	// インスタンス生成に失敗
	return NULL;
}

//=============================
// 初期化処理
//=============================
HRESULT CTriangleFrame::Init(D3DXVECTOR3 posLeft, D3DXVECTOR3 posRight, D3DXVECTOR3 posBase)
{
	// 辺の縁取りの設定
	// 頂点バッファの生成
	CManager::GetRenderer()->GetDevice()->CreateVertexBuffer(sizeof(VERTEX_3D) * 4 * TYPE_MAX,
		D3DUSAGE_WRITEONLY,
		FVF_VERTEX_3D,
		D3DPOOL_MANAGED,
		&m_pVtxBuffEdge,
		NULL);
	VERTEX_3D* pVtxEdge;
	// 頂点バッファをロックし、頂点情報へのポインタを取得
	m_pVtxBuffEdge->Lock(0, 0, (void**)&pVtxEdge, 0);
	for (int nEdge = 0; nEdge < TYPE_MAX; nEdge++)
	{
		// 法線の設定
		pVtxEdge[0].nor = NORMAL;
		pVtxEdge[1].nor = NORMAL;
		pVtxEdge[2].nor = NORMAL;
		pVtxEdge[3].nor = NORMAL;

		// 色の設定
		pVtxEdge[0].col = COLOR_BLACK;
		pVtxEdge[1].col = COLOR_BLACK;
		pVtxEdge[2].col = COLOR_BLACK;
		pVtxEdge[3].col = COLOR_BLACK;

		// テクスチャ座標の設定
		pVtxEdge[0].tex = D3DXVECTOR2(0.0f, 0.0f);
		pVtxEdge[1].tex = D3DXVECTOR2(1.0f, 0.0f);
		pVtxEdge[2].tex = D3DXVECTOR2(0.0f, 1.0f);
		pVtxEdge[3].tex = D3DXVECTOR2(1.0f, 1.0f);

		pVtxEdge += 4;
	}
	// 頂点バッファをアンロック
	m_pVtxBuffEdge->Unlock();

	// 縁の頂点情報設定処理
	SetVtxEdge(posLeft, posRight, posBase);

	// 辺の演出の設定
	// 頂点バッファの生成
	CManager::GetRenderer()->GetDevice()->CreateVertexBuffer(sizeof(VERTEX_3D) * 4 * TYPE_MAX,
		D3DUSAGE_WRITEONLY,
		FVF_VERTEX_3D,
		D3DPOOL_MANAGED,
		&m_pVtxBuffWall,
		NULL);
	VERTEX_3D* pVtxWall;
	// 頂点バッファをロックし、頂点情報へのポインタを取得
	m_pVtxBuffWall->Lock(0, 0, (void**)&pVtxWall, 0);
	for (int nEdge = 0; nEdge < TYPE_MAX; nEdge++)
	{
		// 法線の設定
		pVtxWall[0].nor = NORMAL;
		pVtxWall[1].nor = NORMAL;
		pVtxWall[2].nor = NORMAL;
		pVtxWall[3].nor = NORMAL;

		// 色の設定
		pVtxWall[0].col = COLOR_BLACK;
		pVtxWall[1].col = COLOR_BLACK;
		pVtxWall[2].col = COLOR_BLACK;
		pVtxWall[3].col = COLOR_BLACK;

		// テクスチャ座標の設定
		pVtxWall[0].tex = D3DXVECTOR2(1.0f, 1.0f);
		pVtxWall[1].tex = D3DXVECTOR2(0.0f, 1.0f);
		pVtxWall[2].tex = D3DXVECTOR2(1.0f, 0.0f);
		pVtxWall[3].tex = D3DXVECTOR2(0.0f, 0.0f);

		pVtxWall += 4;
	}
	// 頂点バッファをアンロック
	m_pVtxBuffWall->Unlock();

	// 演出情報設定
	SetVtxWall(posLeft, posRight, posBase);

	// テクスチャインデックスの指定
	m_nTextureIdx = CManager::GetTexture()->Register(TEXTURE_NAME);

	return S_OK;
}

//=============================
// 終了処理
//=============================
void CTriangleFrame::Uninit(void)
{
	if (m_pVtxBuffEdge != NULL)
	{
		m_pVtxBuffEdge->Release();
		m_pVtxBuffEdge = NULL;
	}

	if (m_pVtxBuffWall != NULL)
	{
		m_pVtxBuffWall->Release();
		m_pVtxBuffWall = NULL;
	}
}

//=============================
// 更新処理
//=============================
void CTriangleFrame::Update(void)
{
	switch (CManager::GetMode())
	{
	case CScene::MODE_TUTORIAL:	// tutorial
		UpdateTutorial();
		break;

	case CScene::MODE_GAME:	// game
		UpdateGame();
		break;
	}

	CManager::GetDebugProc()->Print("wallState = %d / wallHeight = %f\n", m_wallState, m_fWallHeight);
}

//=============================
// 描画処理
//=============================
void CTriangleFrame::Draw(void)
{
	LPDIRECT3DDEVICE9 pDevice = CManager::GetRenderer()->GetDevice();	// デバイスの取得
	
	// アルファテストを有効にする
	pDevice->SetRenderState(D3DRS_ALPHATESTENABLE, TRUE);	// アルファテストを有効にする
	pDevice->SetRenderState(D3DRS_ALPHAFUNC, D3DCMP_GREATER);	// 比較方法を設定(基準値より大きい場合描画)
	pDevice->SetRenderState(D3DRS_ALPHAREF, 0);	// アルファテストの参照値を設定(この場合、0より大きい場合は描画)

	// ライトをオフにする
	pDevice->SetRenderState(D3DRS_LIGHTING, FALSE);
	
	// カリングをオフにする
	pDevice->SetRenderState(D3DRS_CULLMODE, D3DCULL_NONE);

	// 頂点バッファをデータストリームに設定
	pDevice->SetStreamSource(0, m_pVtxBuffEdge, 0, sizeof(VERTEX_3D));

	// 頂点フォーマットの設定
	pDevice->SetFVF(FVF_VERTEX_3D);

	for (int nEdge = 0; nEdge < TYPE_MAX; nEdge++)
	{ // エフェクトが使用されている場合
		// ポリゴンの描画
		pDevice->DrawPrimitive(D3DPT_TRIANGLESTRIP, nEdge * 4, 2);
	}

	// 頂点バッファをデータストリームに設定
	pDevice->SetStreamSource(0, m_pVtxBuffWall, 0, sizeof(VERTEX_3D));

	// 頂点フォーマットの設定
	pDevice->SetFVF(FVF_VERTEX_3D);

	// テクスチャの設定
	pDevice->SetTexture(0, CManager::GetTexture()->GetAddress(m_nTextureIdx));

	for (int nWall = 0; nWall < TYPE_MAX; nWall++)
	{ // エフェクトが使用されている場合
	  // ポリゴンの描画
		pDevice->DrawPrimitive(D3DPT_TRIANGLESTRIP, nWall * 4, 2);
	}

	// カリングを元に戻す
	pDevice->SetRenderState(D3DRS_CULLMODE, D3DCULL_CCW);

	// ライトをオンにする
	pDevice->SetRenderState(D3DRS_LIGHTING, TRUE);

	// アルファテストを無効にする
	pDevice->SetRenderState(D3DRS_ALPHATESTENABLE, FALSE);	// アルファテストを無効にする
	pDevice->SetRenderState(D3DRS_ALPHAFUNC, D3DCMP_ALWAYS);	// 比較方法を設定(条件に関わらず描画)
	pDevice->SetRenderState(D3DRS_ALPHAREF, 0);	// アルファテストの参照値を設定(この場合、0より大きい場合は描画)
}

//=============================
// 壁演出の設定処理
//=============================
void CTriangleFrame::SetWallEffect(D3DXCOLOR col, WALLSTATE wallState, float fDest)
{ 
	m_wallcol = col; 
	m_wallState = wallState; 
	m_fWallHeightDest = fDest;
	m_nWallCounter = 0; 
	SetVtxWallCol(); 
}

//=============================
// tutorial処理
//=============================
void CTriangleFrame::UpdateTutorial(void)
{
	D3DXVECTOR3 posLeft = static_cast<CTutorial*>(CManager::GetScene())->GetLeftPlayer()->GetPosition();
	D3DXVECTOR3 posRight = static_cast<CTutorial*>(CManager::GetScene())->GetRightPlayer()->GetPosition();
	D3DXVECTOR3 posBase = static_cast<CTutorial*>(CManager::GetScene())->GetBasePlayer()->GetPosition();

	// 縁の頂点情報設定処理
	SetVtxEdge(posLeft, posRight, posBase);

	// 演出情報設定
	SetVtxWall(posLeft, posRight, posBase);
}

//=============================
// game処理
//=============================
void CTriangleFrame::UpdateGame(void)
{
	if (static_cast<CGame*>(CManager::GetScene())->GetBasePlayer() == NULL)
	{
		return;
	}

	D3DXVECTOR3 posLeft = static_cast<CGame*>(CManager::GetScene())->GetLeftPlayer()->GetPosition();
	D3DXVECTOR3 posRight = static_cast<CGame*>(CManager::GetScene())->GetRightPlayer()->GetPosition();
	D3DXVECTOR3 posBase = static_cast<CGame*>(CManager::GetScene())->GetBasePlayer()->GetPosition();

	// 縁の頂点情報設定処理
	SetVtxEdge(posLeft, posRight, posBase);

	// 演出情報設定
	SetVtxWall(posLeft, posRight, posBase);
}

//=============================
// 縁の更新処理
//=============================
void CTriangleFrame::UpdateEdgeState(void)
{
	switch (m_edgeState)
	{
	case EDGESTATE_NONE:	// 通常
		m_bEdgeChanger = true;
		m_nEdgeCounter = 0;
		break;

	case EDGESTATE_FRASH:	// 点滅
		m_nEdgeCounter++;
		if (m_nEdgeCounter % EDGE_INTERVAL == 0)
		{ // 一定間隔で色を切り替え
			m_bEdgeChanger = m_bEdgeChanger ^ 1;
			SetVtxEdgeCol();
		}
		if (m_nEdgeCounter >= EDGESTATE_FRAME)
		{ // 通常に戻す
			m_bEdgeChanger = true;
			m_nEdgeCounter = 0;
			m_edgeState = EDGESTATE_NONE;
		}
		break;
	}
}

//=============================
// 演出の更新処理
//=============================
void CTriangleFrame::UpdateWallState(void)
{
	float fRate = 0.0f;
	float fHeight = 0.0f;	// 高度格納

	switch (m_wallState)
	{
	case WALLSTATE_NONE:	// 演出なし
		m_fWallHeight = 0.0f;
		m_nWallCounter = 0;
		break;

	case WALLSTATE_UP:	// 上昇
		fRate = (float)m_nWallCounter / (float)WALLSTATE_FRAME;
		m_fWallHeight += (m_fWallHeightDest - m_fWallHeight) * fRate;
		if (m_nWallCounter >= WALLSTATE_FRAME)
		{
			m_nWallCounter = WALLSTATE_FRAME;
		}
		m_nWallCounter++;
		break;

	case WALLSTATE_DOWN:	// 下降
		fRate = (float)m_nWallCounter / (float)WALLSTATE_FRAME;
		m_fWallHeight += (m_fWallHeightDest - m_fWallHeight) * fRate;
		if (m_nWallCounter >= WALLSTATE_FRAME)
		{
			m_nWallCounter = WALLSTATE_FRAME;
		}
		m_nWallCounter++;
		break;
	}
}

//=============================
// 縁の頂点情報設定処理
//=============================
void CTriangleFrame::SetVtxEdge(D3DXVECTOR3 posLeft, D3DXVECTOR3 posRight, D3DXVECTOR3 posBase)
{
	// 縁の演出管理
	UpdateEdgeState();

	VERTEX_3D* pVtxEdge;
	// 頂点バッファをロックし、頂点情報へのポインタを取得
	m_pVtxBuffEdge->Lock(0, 0, (void**)&pVtxEdge, 0);

	float rotY = AngleNormalize(CManager::GetCamera()->GetRotation().y - HALF_D3DXPI);

	for (int nEdge = 0; nEdge < TYPE_MAX; nEdge++)
	{
		switch (nEdge)
		{
		case TYPE_LR:	// LR管理
			pVtxEdge[0].pos.x = posLeft.x + sinf(rotY + HALF_D3DXPI) * EDGE_SIZE;
			pVtxEdge[0].pos.y = posLeft.y + EDGE_HEIGHT;
			pVtxEdge[0].pos.z = posLeft.z + cosf(rotY + HALF_D3DXPI) * EDGE_SIZE;
			pVtxEdge[1].pos.x = posRight.x + sinf(rotY + HALF_D3DXPI) * EDGE_SIZE;
			pVtxEdge[1].pos.y = posRight.y + EDGE_HEIGHT;
			pVtxEdge[1].pos.z = posRight.z + cosf(rotY + HALF_D3DXPI) * EDGE_SIZE;
			pVtxEdge[2].pos.x = posLeft.x + sinf(rotY - HALF_D3DXPI) * EDGE_SIZE;
			pVtxEdge[2].pos.y = posLeft.y + EDGE_HEIGHT;
			pVtxEdge[2].pos.z = posLeft.z + cosf(rotY - HALF_D3DXPI) * EDGE_SIZE;
			pVtxEdge[3].pos.x = posRight.x + sinf(rotY - HALF_D3DXPI) * EDGE_SIZE;
			pVtxEdge[3].pos.y = posRight.y + EDGE_HEIGHT;
			pVtxEdge[3].pos.z = posRight.z + cosf(rotY - HALF_D3DXPI) * EDGE_SIZE;
			break;

		case TYPE_LB:	// LB管理
			pVtxEdge[0].pos.x = posLeft.x + sinf(rotY + HALF_D3DXPI) * EDGE_SIZE;
			pVtxEdge[0].pos.y = posLeft.y + EDGE_HEIGHT;
			pVtxEdge[0].pos.z = posLeft.z + cosf(rotY + HALF_D3DXPI) * EDGE_SIZE;
			pVtxEdge[1].pos.x = posBase.x + sinf(rotY + HALF_D3DXPI) * EDGE_SIZE;
			pVtxEdge[1].pos.y = posBase.y;
			pVtxEdge[1].pos.z = posBase.z + cosf(rotY + HALF_D3DXPI) * EDGE_SIZE;
			pVtxEdge[2].pos.x = posLeft.x + sinf(rotY - HALF_D3DXPI) * EDGE_SIZE;
			pVtxEdge[2].pos.y = posLeft.y + EDGE_HEIGHT;
			pVtxEdge[2].pos.z = posLeft.z + cosf(rotY - HALF_D3DXPI) * EDGE_SIZE;
			pVtxEdge[3].pos.x = posBase.x + sinf(rotY - HALF_D3DXPI) * EDGE_SIZE;
			pVtxEdge[3].pos.y = posBase.y;
			pVtxEdge[3].pos.z = posBase.z + cosf(rotY - HALF_D3DXPI) * EDGE_SIZE;
			break;

		case TYPE_RB:	// RB管理
			pVtxEdge[0].pos.x = posRight.x + sinf(rotY + HALF_D3DXPI) * EDGE_SIZE;
			pVtxEdge[0].pos.y = posRight.y + EDGE_HEIGHT;
			pVtxEdge[0].pos.z = posRight.z + cosf(rotY + HALF_D3DXPI) * EDGE_SIZE;
			pVtxEdge[1].pos.x = posBase.x + sinf(rotY + HALF_D3DXPI) * EDGE_SIZE;
			pVtxEdge[1].pos.y = posBase.y;
			pVtxEdge[1].pos.z = posBase.z + cosf(rotY + HALF_D3DXPI) * EDGE_SIZE;
			pVtxEdge[2].pos.x = posRight.x + sinf(rotY - HALF_D3DXPI) * EDGE_SIZE;
			pVtxEdge[2].pos.y = posRight.y + EDGE_HEIGHT;
			pVtxEdge[2].pos.z = posRight.z + cosf(rotY - HALF_D3DXPI) * EDGE_SIZE;
			pVtxEdge[3].pos.x = posBase.x + sinf(rotY - HALF_D3DXPI) * EDGE_SIZE;
			pVtxEdge[3].pos.y = posBase.y;
			pVtxEdge[3].pos.z = posBase.z + cosf(rotY - HALF_D3DXPI) * EDGE_SIZE;
			break;
		}
		pVtxEdge += 4;
	}
	// 頂点バッファをアンロック
	m_pVtxBuffEdge->Unlock();
}

//=============================
// 縁の頂点色情報設定処理
//=============================
void CTriangleFrame::SetVtxEdgeCol(void)
{
	D3DXCOLOR col;
	if (m_bEdgeChanger == true)
	{
		col = COLOR_BLACK;
	}
	else
	{
		col = m_edgecol;
	}

	VERTEX_3D* pVtxEdge;
	// 頂点バッファをロックし、頂点情報へのポインタを取得
	m_pVtxBuffEdge->Lock(0, 0, (void**)&pVtxEdge, 0);
	for (int nEdge = 0; nEdge < TYPE_MAX; nEdge++)
	{
		// 色の設定
		pVtxEdge[0].col = col;
		pVtxEdge[1].col = col;
		pVtxEdge[2].col = col;
		pVtxEdge[3].col = col;

		pVtxEdge += 4;
	}
	// 頂点バッファをアンロック
	m_pVtxBuffEdge->Unlock();
}

//=============================
// 演出の頂点情報設定処理
//=============================
void CTriangleFrame::SetVtxWall(D3DXVECTOR3 posLeft, D3DXVECTOR3 posRight, D3DXVECTOR3 posBase)
{
	// 演出の更新処理
	UpdateWallState();

	VERTEX_3D* pVtxWall;
	// 頂点バッファをロックし、頂点情報へのポインタを取得
	m_pVtxBuffWall->Lock(0, 0, (void**)&pVtxWall, 0);

	float rotY = AngleNormalize(CManager::GetCamera()->GetRotation().y - HALF_D3DXPI);

	for (int nEdge = 0; nEdge < TYPE_MAX; nEdge++)
	{
		switch (nEdge)
		{
		case TYPE_LR:	// LR管理
			pVtxWall[0].pos.x = posLeft.x;
			pVtxWall[0].pos.y = posLeft.y + EDGE_HEIGHT;
			pVtxWall[0].pos.z = posLeft.z;
			pVtxWall[1].pos.x = posRight.x;
			pVtxWall[1].pos.y = posRight.y + EDGE_HEIGHT;
			pVtxWall[1].pos.z = posRight.z;
			pVtxWall[2].pos.x = posLeft.x;
			pVtxWall[2].pos.y = posLeft.y + EDGE_HEIGHT + m_fWallHeight;
			pVtxWall[2].pos.z = posLeft.z;
			pVtxWall[3].pos.x = posRight.x;
			pVtxWall[3].pos.y = posRight.y + EDGE_HEIGHT + m_fWallHeight;
			pVtxWall[3].pos.z = posRight.z;
			break;

		case TYPE_LB:	// LB管理
			pVtxWall[0].pos.x = posLeft.x;
			pVtxWall[0].pos.y = posLeft.y + EDGE_HEIGHT;
			pVtxWall[0].pos.z = posLeft.z;
			pVtxWall[1].pos.x = posBase.x;
			pVtxWall[1].pos.y = posBase.y;
			pVtxWall[1].pos.z = posBase.z;
			pVtxWall[2].pos.x = posLeft.x;
			pVtxWall[2].pos.y = posLeft.y + EDGE_HEIGHT + m_fWallHeight;
			pVtxWall[2].pos.z = posLeft.z;
			pVtxWall[3].pos.x = posBase.x;
			pVtxWall[3].pos.y = posBase.y + m_fWallHeight;
			pVtxWall[3].pos.z = posBase.z ;
			break;

		case TYPE_RB:	// RB管理
			pVtxWall[0].pos.x = posRight.x;
			pVtxWall[0].pos.y = posRight.y + EDGE_HEIGHT;
			pVtxWall[0].pos.z = posRight.z;
			pVtxWall[1].pos.x = posBase.x;
			pVtxWall[1].pos.y = posBase.y ;
			pVtxWall[1].pos.z = posBase.z;
			pVtxWall[2].pos.x = posRight.x;
			pVtxWall[2].pos.y = posRight.y + EDGE_HEIGHT + m_fWallHeight;
			pVtxWall[2].pos.z = posRight.z;
			pVtxWall[3].pos.x = posBase.x;
			pVtxWall[3].pos.y = posBase.y + m_fWallHeight;
			pVtxWall[3].pos.z = posBase.z;
			break;
		}
		pVtxWall += 4;
	}
	// 頂点バッファをアンロック
	m_pVtxBuffWall->Unlock();
}

//=============================
// 演出の頂点色情報設定処理
//=============================
void CTriangleFrame::SetVtxWallCol(void)
{
	// 色を半透明にする
	m_wallcol.a = WALL_ALPHA;

	VERTEX_3D* pVtxWall;
	// 頂点バッファをロックし、頂点情報へのポインタを取得
	m_pVtxBuffWall->Lock(0, 0, (void**)&pVtxWall, 0);

	for (int nEdge = 0; nEdge < TYPE_MAX; nEdge++)
	{
		// 色の設定
		pVtxWall[0].col = m_wallcol;
		pVtxWall[1].col = m_wallcol;
		pVtxWall[2].col = m_wallcol;
		pVtxWall[3].col = m_wallcol;

		pVtxWall += 4;
	}

	// 頂点バッファをアンロック
	m_pVtxBuffWall->Unlock();
}