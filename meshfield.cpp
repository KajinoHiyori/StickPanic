//========================================================
// 
// メッシュフィールド処理[meshfield.cpp]
// Author : Kajino Hiyori _Create2026/06/12
//
//========================================================
//=============================
// インクルードファイル
//=============================
#include "meshfield.h"
#include "renderer.h"
#include "manager.h"
#include "texture.h"
#include "debugproc.h"
#include "textreader.h"
#include "input.h"

//=============================
// マクロ定義
//=============================
#define FILENAME		("data\\SCRIPTS\\meshfield.txt")	// スクリプト
#define	FIELD_WIDTH		(FIELD_SIZE / 2)	// 幅
#define FIELD_DEPTH		(FIELD_SIZE / 2)	// 奥行
#define PRIMITIVE		(DIVISION_W * DIVISION_D * 2 + (DIVISION_D - 1) * 4)	// プリミティブ数
#define INDEX			(PRIMITIVE + 2)											// インデックス数
#define HEIGHT			(0.0f)		// 高さ
#define MOVE			(1.5f)		// 移動量
#define ROTATE			(0.05f)		// 回転量
#define TEXTURESIZE		(3.0f)		// テクスチャ読み込み幅
#define NORMAL			(D3DXVECTOR3(0.0f, 1.0f, 0.0f))	// 基本の法線
#define MAX_HEIGHT		(13)	// 高度制限
#define RAND_IDX		(3)		// ランダム高度変更

//=============================
// コンストラクタ
//=============================
CMeshField::CMeshField(CObject::PRIORITY priority): CObject(priority)
{
	m_pVtxBuff = NULL;		// 頂点バッファへのポインタ
	m_pIdxBuff = NULL;		// インデックスバッファへのポインタ
	m_pos = INIT_D3DVEC3;	// メッシュフィールドの位置
	m_rot = INIT_D3DVEC3;	// メッシュフィールドの向き
	m_nIdxTexture = -1;		// テクスチャへのインデックス
	m_pFileName = NULL;			// ファイル名
	memset(&m_aPosVtx[0], 0, sizeof m_aPosVtx);	// 頂点座標
	memset(&m_aNor[0], 0, sizeof m_aNor);		// 法線情報
}

//=============================
// デストラクタ
//=============================
CMeshField::~CMeshField()
{

}

//=============================
// メッシュフィールド生成処理
//=============================
CMeshField* CMeshField::Create(D3DXVECTOR3 pos, TYPE type)
{
	CMeshField* pMeshField = NULL;	// オブジェクトへのポインタを用意
	if (pMeshField == NULL)
	{ // NULLが設定できている場合
		pMeshField = new CMeshField;
		if (pMeshField != NULL)
		{ // インスタンス生成に成功した場合
			// 初期化処理
			pMeshField->Init(pos, type);
			return pMeshField;
		}
	}
	// インスタンス生成に失敗
	return NULL;
}

//=============================
// 初期化処理
//=============================
HRESULT CMeshField::Init(D3DXVECTOR3 pos, TYPE type)
{
	// デバイスの取得
	CRenderer* pRenderer = CManager::GetRenderer();
	LPDIRECT3DDEVICE9 pDevice = pRenderer->GetDevice();

	// 初期化
	m_pos = pos;
	m_rot = INIT_D3DVEC3;
	m_pVtxBuff = NULL;
	m_pIdxBuff = NULL;

	// 外部ファイル
	CTextReader* pText = NULL;
	if (pText == NULL)
	{
		pText = new CTextReader;	// インスタンス生成
		if (pText == NULL)
		{ // テキスト生成に失敗
			return E_FAIL;
		}
	}
	// 外部ファイルを読み込む
	pText->Load(FILENAME);

	// テクスチャの読み込み
	CTexture* pTexture = CManager::GetTexture();
	m_nIdxTexture = pTexture->Register(pText->GetFileNameField(0));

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

	for (int nCntDepth = 0; nCntDepth < DEPTH_SIZE; nCntDepth++)
	{
		for (int nCntWidth = 0; nCntWidth < WIDTH_SIZE; nCntWidth++)
		{
			// 頂点座標の設定
			m_aPosVtx[nCntWidth + nCntDepth * WIDTH_SIZE].x = FIELD_SIZE / DIVISION_W * nCntWidth - FIELD_SIZE / DIVISION_W * DIVISION_W / 2;
			m_aPosVtx[nCntWidth + nCntDepth * WIDTH_SIZE].y = 0.0f;
			m_aPosVtx[nCntWidth + nCntDepth * WIDTH_SIZE].z = FIELD_SIZE / DIVISION_D * -nCntDepth + FIELD_SIZE / DIVISION_D * DIVISION_D / 2;

			// 高度のランダム化
			if (type == TYPE_UNEVEN)
			{ // 凹凸有
				if (nCntWidth >= RAND_IDX && nCntWidth < WIDTH_SIZE - RAND_IDX && nCntDepth >= RAND_IDX && nCntDepth < DEPTH_SIZE - RAND_IDX)
				{
					m_aPosVtx[nCntWidth + nCntDepth * WIDTH_SIZE].y = rand() % MAX_HEIGHT * 10.0f;
				}
			}
			else
			{ // 平面
				m_aPosVtx[nCntWidth + nCntDepth * WIDTH_SIZE].y = 0.0f;
			}

			// テクスチャ座標の設定
			pVtx[nCntWidth + nCntDepth * WIDTH_SIZE].tex.x = (float)(nCntWidth) * TEXTURESIZE;
			pVtx[nCntWidth + nCntDepth * WIDTH_SIZE].tex.y = (float)(nCntDepth) * TEXTURESIZE;
		}
	}


	// 法線設定
	SetNormalize();

	// 頂点バッファの設定
	for (int nCntVtx = 0; nCntVtx < VERTEX ;nCntVtx++)
	{

		// 頂点座標の設定
		pVtx[nCntVtx].pos = m_aPosVtx[nCntVtx];

		// 法線の設定
		pVtx[nCntVtx].nor = m_aNor[nCntVtx];

		// 頂点カラーの設定
		pVtx[nCntVtx].col = COLOR_WHITE;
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

	int nCntDepth = 0;	// 段ずれの回数をカウント

	// 頂点番号データを設定
	for (int nCntVtx = 0; nCntVtx < INDEX / 2; nCntVtx++)
	{
		if (nCntVtx == 0)
		{
			pIdx[0] = nCntVtx + WIDTH_SIZE;
			pIdx[1] = nCntVtx;
		}
		else if (nCntVtx % (DIVISION_W + 2) == WIDTH_SIZE)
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

	// テキストの破棄
	if (pText != NULL)
	{
		delete pText;
		pText = NULL;
	}

	return S_OK;
}

//=============================
// 終了処理
//=============================
void CMeshField::Uninit(void)
{
	// テクスチャの破棄
	m_nIdxTexture = -1;
	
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
void CMeshField::Update(void)
{
}

//=============================
// 描画処理
//=============================
void CMeshField::Draw(void)
{
	// デバイスの取得
	CRenderer* pRenderer = CManager::GetRenderer();
	LPDIRECT3DDEVICE9 pDevice = pRenderer->GetDevice();

	// テクスチャの読み込み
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

	// メッシュフィールドの描画
	pDevice->DrawIndexedPrimitive(D3DPT_TRIANGLESTRIP, 0, 0, VERTEX, 0, PRIMITIVE);		// 描画するプリミティブの数
}

//=============================
// 高度設定
//=============================
float CMeshField::GetHeight(D3DXVECTOR3 pos, D3DXVECTOR3* pNor)
{
	// デバッグ情報
	CDebugProc* pDebugProc = CManager::GetDebugProc();

	float fHeight = 0.0f;			// 返り値
	D3DXVECTOR3 vecToPos[VERTEX];	// 対象物へのベクトル
	D3DXVECTOR3 vecLine0, vecLine1, vecLine2;	// 三角形の範囲指定

	if (pos.x < -FIELD_SIZE || pos.x > FIELD_SIZE || pos.z < -FIELD_SIZE || pos.z > FIELD_SIZE)
	{ // 吹き飛ばし対策
		return fHeight;
	}

	for (int nCntVtx = 0; nCntVtx < VERTEX; nCntVtx++)
	{
		vecToPos[nCntVtx] = pos - m_aPosVtx[nCntVtx];	// 各頂点から対象物へのベクトルを格納
	}

	// どの区画の上に乗っているかを判定
	int nRateX = static_cast<int>((m_aPosVtx[DIVISION_W].x + pos.x) / (m_aPosVtx[1].x - m_aPosVtx[0].x));				// メッシュ上における対象物の位置[X]
	int nRateZ = static_cast<int>((m_aPosVtx[DIVISION_D].z - pos.z) / (m_aPosVtx[0].z - m_aPosVtx[WIDTH_SIZE].z));	// メッシュ上における対象物の位置[Z]
	int mainVtx = nRateZ * WIDTH_SIZE + nRateX;

	if (mainVtx > VERTEX && mainVtx < 0)
	{
		return 0.0f;
	}

	// 三角形判定△
	vecLine0 = m_aPosVtx[mainVtx + WIDTH_SIZE] - m_aPosVtx[mainVtx];
	vecLine1 = m_aPosVtx[mainVtx + WIDTH_SIZE + 1] - m_aPosVtx[mainVtx + WIDTH_SIZE];
	vecLine2 = m_aPosVtx[mainVtx] - m_aPosVtx[mainVtx + WIDTH_SIZE + 1];

	if ((vecLine0.z * vecToPos[mainVtx].x) - (vecLine0.x * vecToPos[mainVtx].z) <= 0.0f
		&& (vecLine1.z * vecToPos[mainVtx + WIDTH_SIZE].x) - (vecLine1.x * vecToPos[mainVtx + WIDTH_SIZE].z) <= 0.0f
		&& (vecLine2.z * vecToPos[mainVtx + WIDTH_SIZE + 1].x) - (vecLine2.x * vecToPos[mainVtx + WIDTH_SIZE + 1].z) <= 0.0f)
	{ // 対象物がポリゴン上にある
		D3DXVECTOR3 nor;	// 面の法線を格納
		D3DXVECTOR3 vec1 = m_aPosVtx[mainVtx] - m_aPosVtx[mainVtx + WIDTH_SIZE];
		D3DXVECTOR3 vec2 = m_aPosVtx[mainVtx + WIDTH_SIZE + 1] - m_aPosVtx[mainVtx + WIDTH_SIZE];
		D3DXVec3Cross(&nor, &vec1, &vec2);
		D3DXVec3Normalize(&nor, &nor);

		if (m_aNor[mainVtx + WIDTH_SIZE].y != 0.0f)
		{ // 法線yが0.0fでない場合[0割り対策]
			fHeight = ((-(pos.x - m_aPosVtx[mainVtx + WIDTH_SIZE].x) * nor.x - (pos.z - m_aPosVtx[mainVtx + WIDTH_SIZE].z) * nor.z) / nor.y) + m_aPosVtx[mainVtx + WIDTH_SIZE].y;
			if (pNor != NULL)
			{
				*pNor = nor;
			}
			return fHeight;
		}
	}

	// 逆三角形判定▽
	vecLine0 = m_aPosVtx[mainVtx + 1] - m_aPosVtx[mainVtx];
	vecLine1 = m_aPosVtx[mainVtx + WIDTH_SIZE + 1] - m_aPosVtx[mainVtx + 1];
	vecLine2 = m_aPosVtx[mainVtx] - m_aPosVtx[mainVtx + WIDTH_SIZE + 1];

	if ((vecLine0.z * vecToPos[mainVtx].x) - (vecLine0.x * vecToPos[mainVtx].z) >= 0.0f
		&& (vecLine1.z * vecToPos[mainVtx + 1].x) - (vecLine1.x * vecToPos[mainVtx + 1].z) >= 0.0f
		&& (vecLine2.z * vecToPos[mainVtx + WIDTH_SIZE + 1].x) - (vecLine2.x * vecToPos[mainVtx + WIDTH_SIZE + 1].z) >= 0.0f)
	{ // 対象物がポリゴン上にある
		D3DXVECTOR3 nor;	// 面の法線を格納
		D3DXVECTOR3 vec1 = m_aPosVtx[mainVtx + WIDTH_SIZE + 1] - m_aPosVtx[mainVtx + 1];
		D3DXVECTOR3 vec2 = m_aPosVtx[mainVtx] - m_aPosVtx[mainVtx + 1];
		D3DXVec3Cross(&nor, &vec1, &vec2);
		D3DXVec3Normalize(&nor, &nor);

		if (m_aNor[mainVtx + 1].y != 0.0f)
		{ // 法線yが0.0fでない場合[0割り対策]
			fHeight = ((-(pos.x - m_aPosVtx[mainVtx + 1].x) * nor.x - (pos.z - m_aPosVtx[mainVtx + 1].z) * nor.z) / nor.y) + m_aPosVtx[mainVtx + 1].y;
			if (pNor != NULL)
			{
				*pNor = nor;
			}
			return fHeight;
		}
	}

	return fHeight;
}

//=============================
// 法線設定
//=============================
void CMeshField::SetNormalize(void)
{
	D3DXVECTOR3 nor, nor1, nor2, nor3, nor4, nor5, nor6;	// 法線を格納
	D3DXVECTOR3 vec1, vec2;	// 方向ベクトルを格納
	
	for (int nCntDepth = 0; nCntDepth < DEPTH_SIZE; nCntDepth++)
	{
		for (int nCntWidth = 0; nCntWidth < WIDTH_SIZE; nCntWidth++)
		{
			// 法線を必要とする頂点を中心とした際の頂点情報
			int nLeftTop		= (nCntDepth - 1)	* WIDTH_SIZE + (nCntWidth - 1);		// 左上頂点
			int nCenterTop		= (nCntDepth - 1)	* WIDTH_SIZE + nCntWidth;			// 中央上頂点
			int nRightTop		= (nCntDepth - 1)	* WIDTH_SIZE + (nCntWidth + 1);		// 右上頂点
			int nLeftMiddle		= nCntDepth			* WIDTH_SIZE + (nCntWidth - 1);		// 左中段頂点
			int nCenterMiddle	= nCntDepth			* WIDTH_SIZE + nCntWidth;			// 中央中段頂点
			int nRightMiddle	= nCntDepth			* WIDTH_SIZE + (nCntWidth + 1);		// 右中段頂点
			int nLeftDown		= (nCntDepth + 1)	* WIDTH_SIZE + (nCntWidth - 1);		// 左下頂点
			int nCenterDown		= (nCntDepth + 1)	* WIDTH_SIZE + nCntWidth;			// 中央下頂点
			int nRightDown		= (nCntDepth + 1)	* WIDTH_SIZE + (nCntWidth + 1);		// 右下頂点

			if (nCntWidth == 0 && nCntDepth == 0)
			{ // 左上
				vec1 = m_aPosVtx[nCenterMiddle] - m_aPosVtx[nCenterDown];
				vec2 = m_aPosVtx[nRightDown] - m_aPosVtx[nCenterDown];
				D3DXVec3Cross(&nor1, &vec1, &vec2);
				D3DXVec3Normalize(&nor1, &nor1);
				vec1 = m_aPosVtx[nRightDown] - m_aPosVtx[nRightMiddle];
				vec2 = m_aPosVtx[nCenterMiddle] - m_aPosVtx[nRightMiddle];
				D3DXVec3Cross(&nor2, &vec1, &vec2);
				D3DXVec3Normalize(&nor2, &nor2);
				nor = (nor1 + nor2) / 2.0f;
			}
			else if (nCntWidth == DIVISION_W && nCntDepth == 0)
			{ // 右上
				vec1 = m_aPosVtx[nCenterDown] - m_aPosVtx[nCenterMiddle];
				vec2 = m_aPosVtx[nLeftMiddle] - m_aPosVtx[nCenterMiddle];
				D3DXVec3Cross(&nor, &vec1, &vec2);
			}
			else if (nCntWidth == 0 && nCntDepth == DIVISION_D)
			{ // 左下
				vec1 = m_aPosVtx[nCenterTop] - m_aPosVtx[nCenterMiddle];
				vec2 = m_aPosVtx[nRightMiddle] - m_aPosVtx[nCenterMiddle];
				D3DXVec3Cross(&nor, &vec1, &vec2);
			}
			else if (nCntWidth == DIVISION_W && nCntDepth == DIVISION_D)
			{ // 右下
				vec1 = m_aPosVtx[nLeftTop] - m_aPosVtx[nLeftMiddle];
				vec2 = m_aPosVtx[nCenterMiddle] - m_aPosVtx[nLeftMiddle];
				D3DXVec3Cross(&nor1, &vec1, &vec2);
				D3DXVec3Normalize(&nor1, &nor1);
				vec1 = m_aPosVtx[nLeftMiddle] - m_aPosVtx[nCenterTop];
				vec2 = m_aPosVtx[nLeftTop] - m_aPosVtx[nCenterTop];
				D3DXVec3Cross(&nor2, &vec1, &vec2);
				D3DXVec3Normalize(&nor2, &nor2);
				nor = (nor1 + nor2) / 2.0f;
			}
			else if (nCntDepth == 0)
			{ // 上端[左上/右上を除く]
				vec1 = m_aPosVtx[nCenterDown] - m_aPosVtx[nCenterMiddle];
				vec2 = m_aPosVtx[nLeftMiddle] - m_aPosVtx[nCenterMiddle];
				D3DXVec3Cross(&nor1, &vec1, &vec2);
				D3DXVec3Normalize(&nor1, &nor1);
				vec1 = m_aPosVtx[nCenterMiddle] - m_aPosVtx[nCenterDown];
				vec2 = m_aPosVtx[nRightDown] - m_aPosVtx[nCenterDown];
				D3DXVec3Cross(&nor2, &vec1, &vec2);
				D3DXVec3Normalize(&nor2, &nor2);
				vec1 = m_aPosVtx[nRightDown] - m_aPosVtx[nRightMiddle];
				vec2 = m_aPosVtx[nCenterMiddle] - m_aPosVtx[nRightMiddle];
				D3DXVec3Cross(&nor3, &vec1, &vec2);
				D3DXVec3Normalize(&nor3, &nor3);
				nor = (nor1 + nor2 + nor3) / 3.0f;
			}
			else if (nCntDepth == DIVISION_D)
			{ // 下端[左下/右下を除く]
				vec1 = m_aPosVtx[nCenterTop] - m_aPosVtx[nCenterMiddle];
				vec2 = m_aPosVtx[nRightMiddle] - m_aPosVtx[nCenterMiddle];
				D3DXVec3Cross(&nor1, &vec1, &vec2);
				D3DXVec3Normalize(&nor1, &nor1);
				vec1 = m_aPosVtx[nLeftTop] - m_aPosVtx[nLeftMiddle];
				vec2 = m_aPosVtx[nCenterMiddle] - m_aPosVtx[nLeftMiddle];
				D3DXVec3Cross(&nor2, &vec1, &vec2);
				D3DXVec3Normalize(&nor2, &nor2);
				vec1 = m_aPosVtx[nCenterMiddle] - m_aPosVtx[nCenterTop];
				vec2 = m_aPosVtx[nLeftTop] - m_aPosVtx[nCenterTop];
				D3DXVec3Cross(&nor3, &vec1, &vec2);
				D3DXVec3Normalize(&nor3, &nor3);
				nor = (nor1 + nor2 + nor3) / 3.0f;
			}
			else if (nCntWidth == 0)
			{ // 左端
				vec1 = m_aPosVtx[nCenterTop] - m_aPosVtx[nCenterMiddle];
				vec2 = m_aPosVtx[nRightMiddle] - m_aPosVtx[nCenterMiddle];
				D3DXVec3Cross(&nor1, &vec1, &vec2);
				D3DXVec3Normalize(&nor1, &nor1);
				vec1 = m_aPosVtx[nCenterMiddle] - m_aPosVtx[nCenterDown];
				vec2 = m_aPosVtx[nRightDown] - m_aPosVtx[nCenterDown];
				D3DXVec3Cross(&nor2, &vec1, &vec2);
				D3DXVec3Normalize(&nor2, &nor2);
				vec1 = m_aPosVtx[nRightDown] - m_aPosVtx[nRightMiddle];
				vec2 = m_aPosVtx[nCenterMiddle] - m_aPosVtx[nRightMiddle];
				D3DXVec3Cross(&nor3, &vec1, &vec2);
				D3DXVec3Normalize(&nor3, &nor3);
				nor = (nor1 + nor2 + nor3) / 3.0f;
			}
			else if (nCntWidth == DIVISION_D)
			{ // 右端
				vec1 = m_aPosVtx[nCenterDown] - m_aPosVtx[nCenterMiddle];
				vec2 = m_aPosVtx[nLeftMiddle] - m_aPosVtx[nCenterMiddle];
				D3DXVec3Cross(&nor1, &vec1, &vec2);
				D3DXVec3Normalize(&nor1, &nor1);
				vec1 = m_aPosVtx[nLeftTop] - m_aPosVtx[nLeftMiddle];
				vec2 = m_aPosVtx[nCenterMiddle] - m_aPosVtx[nLeftMiddle];
				D3DXVec3Cross(&nor2, &vec1, &vec2);
				D3DXVec3Normalize(&nor2, &nor2);
				vec1 = m_aPosVtx[nCenterMiddle] - m_aPosVtx[nCenterTop];
				vec2 = m_aPosVtx[nLeftTop] - m_aPosVtx[nCenterTop];
				D3DXVec3Cross(&nor3, &vec1, &vec2);
				D3DXVec3Normalize(&nor3, &nor3);
				nor = (nor1 + nor2 + nor3) / 3.0f;
			}
			else
			{ // 6つの法線を持つ頂点
				vec1 = m_aPosVtx[nCenterTop] - m_aPosVtx[nCenterMiddle];
				vec2 = m_aPosVtx[nRightMiddle] - m_aPosVtx[nCenterMiddle];
				D3DXVec3Cross(&nor1, &vec1, &vec2);
				D3DXVec3Normalize(&nor1, &nor1);
				vec1 = m_aPosVtx[nCenterDown] - m_aPosVtx[nCenterMiddle];
				vec2 = m_aPosVtx[nLeftMiddle] - m_aPosVtx[nCenterMiddle];
				D3DXVec3Cross(&nor2, &vec1, &vec2);
				D3DXVec3Normalize(&nor2, &nor2);
				vec1 = m_aPosVtx[nLeftTop] - m_aPosVtx[nLeftMiddle];
				vec2 = m_aPosVtx[nCenterMiddle] - m_aPosVtx[nLeftMiddle];
				D3DXVec3Cross(&nor3, &vec1, &vec2);
				D3DXVec3Normalize(&nor3, &nor3);
				vec1 = m_aPosVtx[nCenterMiddle] - m_aPosVtx[nCenterTop];
				vec2 = m_aPosVtx[nLeftTop] - m_aPosVtx[nCenterTop];
				D3DXVec3Cross(&nor4, &vec1, &vec2);
				D3DXVec3Normalize(&nor4, &nor4);
				vec1 = m_aPosVtx[nCenterMiddle] - m_aPosVtx[nCenterDown];
				vec2 = m_aPosVtx[nRightDown] - m_aPosVtx[nCenterDown];
				D3DXVec3Cross(&nor5, &vec1, &vec2);
				D3DXVec3Normalize(&nor5, &nor5);
				vec1 = m_aPosVtx[nRightDown] - m_aPosVtx[nRightMiddle];
				vec2 = m_aPosVtx[nCenterMiddle] - m_aPosVtx[nRightMiddle];
				D3DXVec3Cross(&nor6, &vec1, &vec2);
				D3DXVec3Normalize(&nor6, &nor6);
				nor = (nor1 + nor2 + nor3 + nor4 + nor5 + nor6) / 6.0f;
			}
			// 法線の正規化
			D3DXVec3Normalize(&nor, &nor);
			int nIdx = nCntDepth * WIDTH_SIZE + nCntWidth;
			m_aNor[nCntDepth * WIDTH_SIZE + nCntWidth] = nor;
		}
	}
}