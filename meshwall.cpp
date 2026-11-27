//========================================================
// 
// メッシュウォール処理[meshwall.h]
// Author : Kajino Hiyori _Create2026/07/06
//
//========================================================
#include "meshwall.h"
#include "manager.h"
#include "renderer.h"
#include "texture.h"

//=============================
// マクロ定義
//=============================
#define DIVISION_W	(4)								// 横の分割数
#define DIVISION_H	(4)								// 高さの分割数
#define WIDTH_SIZE	(DIVISION_W + 1)				// 横幅の大きさ
#define HEIGHT_SIZE	(DIVISION_H + 1)					// 奥行きの大きさ
#define PRIMITIVE	(DIVISION_W * DIVISION_H * 2 + (DIVISION_H - 1) * 4)	// プリミティブ数
#define INDEX		(PRIMITIVE + 2)					// インデックス数
#define VERTEX		(WIDTH_SIZE * HEIGHT_SIZE)		// 頂点数
#define TEXTURE		(4.0f)		// テクスチャの細かさ
#define SIZE		(500.0f)	// 高さ
#define SIZE_WIDTH	(5500.0f)	// 幅
#define NORMAL		(D3DXVECTOR3(0.0f, 0.0f, -1.0f))	// 法線
#define DEFAULT		(D3DXVECTOR3(0.0f, 0.0f, 0.0f))		// デフォルト

//=============================
// 静的メンバ変数宣言
//=============================
const char* CMeshWall::m_pFilename =
{
	"data\\TEXTURE\\bg.jpg"
};

//=============================
// コンストラクタ
//=============================
CMeshWall::CMeshWall(CObject::PRIORITY priority) : CObject(priority)
{
	m_pVtxBuff = NULL;	// 頂点バッファへのポインタ
	m_pIdxBuff = NULL;	// インデックスバッファへのポインタ
	m_pos = INIT_D3DVEC3;	// メッシュフィールドの位置
	m_rot = INIT_D3DVEC3;	// メッシュフィールドの向き
	m_col = COLOR_WHITE;	// 色
	m_nIdxTexture = -1;		// テクスチャインデックス
}

//=============================
// デストラクタ
//=============================
CMeshWall::~CMeshWall()
{

}

//=============================
// メッシュウォール生成処理
//=============================
CMeshWall* CMeshWall::Create(D3DXVECTOR3 pos, D3DXVECTOR3 rot)
{
	CMeshWall* pMeshWall = NULL;	// オブジェクトへのポインタを用意
	if (pMeshWall == NULL)
	{ // NULLが設定できている場合
		pMeshWall = new CMeshWall;
		if (pMeshWall != NULL)
		{ // インスタンス生成に成功した場合
			// 初期化処理
			pMeshWall->Init(pos, rot);

			return pMeshWall;
		}
	}
	// インスタンス生成に失敗
	return NULL;
}

//=============================
// 初期化処理
//=============================
HRESULT CMeshWall::Init(D3DXVECTOR3 pos, D3DXVECTOR3 rot)
{
	// デバイスの取得
	CRenderer* pRenderer = CManager::GetRenderer();
	LPDIRECT3DDEVICE9 pDevice = pRenderer->GetDevice();

	// テクスチャの設定
	CTexture* pTexture = CManager::GetTexture();
	m_nIdxTexture = pTexture->Register(m_pFilename);

	// 初期化
	m_pos = pos;
	m_rot = rot;
	m_col = COLOR_WHITE;

	// 頂点バッファの生成
	pDevice->CreateVertexBuffer(sizeof(VERTEX_3D) * VERTEX,	// 確保するバッファのサイズ
		D3DUSAGE_WRITEONLY,
		FVF_VERTEX_3D,									// 頂点フォーマット
		D3DPOOL_MANAGED,
		&m_pVtxBuff,
		NULL);

	VERTEX_3D* pVtx;
	// 頂点バッファをロックし、頂点情報へのポインタを取得
	m_pVtxBuff->Lock(0, 0, (void**)&pVtx, 0);

	for (int nCntHeight = 0; nCntHeight < HEIGHT_SIZE; nCntHeight++, pVtx += WIDTH_SIZE)
	{
		for (int nCntWidth = 0; nCntWidth < WIDTH_SIZE; nCntWidth++)
		{
			// 頂点座標の設定
			pVtx[nCntWidth].pos.x = sinf(-D3DX_PI / (DIVISION_W / 2) * (nCntWidth)) * SIZE_WIDTH;
			pVtx[nCntWidth].pos.y = nCntHeight * SIZE;
			pVtx[nCntWidth].pos.z = cosf(-D3DX_PI / (DIVISION_W / 2) * (nCntWidth)) * SIZE_WIDTH;
			
			// テクスチャ座標の設定
			pVtx[nCntWidth].tex.x = (float)nCntWidth * TEXTURE;
			pVtx[nCntWidth].tex.y = (float)nCntHeight / (float)(HEIGHT_SIZE - 1);

			// 法線の設定
			pVtx[nCntWidth].nor = NORMAL;

			// 頂点カラーの設定
			pVtx[nCntWidth].col = m_col;
		}
	}

	// 頂点バッファをアンロック
	m_pVtxBuff->Unlock();

	// インデックスバッファの生成
	pDevice->CreateIndexBuffer(sizeof(WORD) * INDEX,	// 確保するバッファのサイズ
		D3DUSAGE_WRITEONLY,
		D3DFMT_INDEX16,
		D3DPOOL_MANAGED,
		&m_pIdxBuff,
		NULL);

	WORD* pIdx;	// インデックス情報へのポインタ	
	// インデックスバッファをロックし、頂点番号へのポインタを取得
	m_pIdxBuff->Lock(0, 0, (void**)&pIdx, 0);

	// 頂点番号データを設定
	int nCntDepth = 0;	// 段ずれの回数をカウント

	for (int nCntVtx = 0; nCntVtx < INDEX / 2; nCntVtx++)
	{
		if (nCntVtx % (DIVISION_W + 2) == WIDTH_SIZE)
		{
			nCntDepth++;	// 段ずれの回数を追加
			pIdx[0] = nCntVtx - nCntDepth;
			pIdx[1] = nCntVtx - nCntDepth + (DIVISION_W + 2);
		}
		else
		{
			pIdx[0] = nCntVtx - nCntDepth + WIDTH_SIZE;
			pIdx[1] = nCntVtx - nCntDepth;
		}
		pIdx += 2;
	}

	// インデックスバッファをアンロック
	m_pIdxBuff->Unlock();

	return S_OK;
}

//=============================
// 終了処理
//=============================
void CMeshWall::Uninit(void)
{
	// 頂点バッファの破棄
	if (m_pVtxBuff != NULL)
	{
		m_pVtxBuff->Release();
		m_pVtxBuff = NULL;
	}

	// インデックスバッファの破棄
	if (m_pIdxBuff != NULL)
	{
		m_pIdxBuff->Release();
		m_pIdxBuff = NULL;
	}
}

//=============================
// 更新処理
//=============================
void CMeshWall::Update(void)
{
	
}

//=============================
// 描画処理
//=============================
void CMeshWall::Draw(void)
{
	// デバイスの取得
	CRenderer* pRenderer = CManager::GetRenderer();
	LPDIRECT3DDEVICE9 pDevice = pRenderer->GetDevice();
	// テクスチャの取得
	CTexture* pTexture = CManager::GetTexture();

	D3DXMATRIX mtxRot, mtxTrans;	// 計算用マトリックス

	// ワールドマトリックスの初期化(デフォルトの値にする)
	D3DXMatrixIdentity(&m_mtxWorld);

	// 向きを反映
	D3DXMatrixRotationYawPitchRoll(&mtxRot, m_rot.y, m_rot.x, m_rot.z);
	D3DXMatrixMultiply(&m_mtxWorld, &m_mtxWorld, &mtxRot);

	// 位置を反映
	D3DXMatrixTranslation(&mtxTrans, m_pos.x, m_pos.y, m_pos.z);
	D3DXMatrixMultiply(&m_mtxWorld, &m_mtxWorld, &mtxTrans);

	// ワールドマトリックスの設定
	pDevice->SetTransform(D3DTS_WORLD, &m_mtxWorld);

	// 頂点バッファをデータストリームに設定
	pDevice->SetStreamSource(0, m_pVtxBuff, 0, sizeof(VERTEX_3D));

	// インデックスバッファをデータストリームに設定
	pDevice->SetIndices(m_pIdxBuff);

	// 頂点フォーマットの設定
	pDevice->SetFVF(FVF_VERTEX_3D);

	// テクスチャの設定
	pDevice->SetTexture(0, pTexture->GetAddress(m_nIdxTexture));

	// メッシュスカイの描画
	pDevice->DrawIndexedPrimitive(D3DPT_TRIANGLESTRIP,
		0,
		0,
		VERTEX,			// 必要な頂点数
		0,
		PRIMITIVE);		// 描画するプリミティブの数
}
