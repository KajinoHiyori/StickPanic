//========================================================
// 
// ゲージ処理[gauge.cpp]
// Author : Kajino Hiyori _Create2026/07/09
//
//========================================================
//=============================
// インクルードファイル
//=============================
#include "gauge.h"
#include "renderer.h"
#include "manager.h"
#include "texture.h"
#include "polygon3D.h"

//=============================
// マクロ定義
//=============================
#define NORMALIZE_POSX	(GAUGE_WIDTH * 0.038f)	// inGaugeの位置調整[X]

//=============================
// 静的メンバ変数宣言
//=============================
const char* CGauge::m_apFileName[] =	// テクスチャ名
{
	"data\\TEXTURE\\gauge\\battery_000.png",
	"data\\TEXTURE\\gauge\\battery_001.png",
	"data\\TEXTURE\\gauge\\battery_002.png",
};

//=============================
// コンストラクタ
//=============================
CGauge::CGauge()
{
	// 初期化
	m_pos = INIT_D3DVEC3;	// 位置
	memset(&m_aPolygon3D[0], 0, sizeof m_aPolygon3D);	// ポリゴン3D情報
	m_nMaxGauge = 0;		// ゲージ最大値
	m_col = COLOR_WHITE;	// ゲージ色
}

//=============================
// デストラクタ
//=============================
CGauge::~CGauge()
{

}

//=============================
// ゲージ生成処理
//=============================
CGauge* CGauge::Create(D3DXVECTOR3 pos, int nMaxGauge, float fResidue, D3DXCOLOR col)
{
	CGauge* pGauge = NULL;
	if (pGauge == NULL)
	{
		pGauge = new CGauge;
		if (pGauge != NULL)
		{ // インスタンス生成に成功
			pGauge->Init(pos, nMaxGauge, fResidue, col);
			return pGauge;
		}
	}
	return NULL;	// インスタンス生成に失敗
}

//=============================
// 初期化処理
//=============================
HRESULT CGauge::Init(D3DXVECTOR3 pos, int nMaxGauge, float fResidue, D3DXCOLOR col)
{
	// テクスチャ情報取得
	CTexture* pTexture = CManager::GetTexture();

	// 値設定
	m_pos = INIT_D3DVEC3;
	m_col = col;
	m_nMaxGauge = nMaxGauge;
	float fWidth = 0.0f;	// バッテリー幅

	// ゲージの管理
	for (int nCntGauge = 0; nCntGauge < TYPE_MAX; nCntGauge++)
	{
		// ポリゴン生成
		switch (nCntGauge)
		{
		case TYPE_BG:	// 背景
			m_aPolygon3D[nCntGauge] = CPolygon3D::Create(D3DXVECTOR3(pos.x + NORMALIZE_POSX, pos.y, pos.z), INIT_D3DVEC3, COLOR_WHITE, INGAUGE_WIDTH, INGAUGE_HEIGHT, CPolygon3D::LEFT_MIDDLE);
			break;

		case TYPE_GAUGE:	// ゲージ
			fWidth = fResidue / (float)m_nMaxGauge;
			m_aPolygon3D[nCntGauge] = CPolygon3D::Create(D3DXVECTOR3(pos.x + NORMALIZE_POSX, pos.y, pos.z), INIT_D3DVEC3, m_col, fWidth * INGAUGE_WIDTH, INGAUGE_HEIGHT, CPolygon3D::LEFT_MIDDLE);
			break;

		case TYPE_FRAME:	// フレーム
			m_aPolygon3D[nCntGauge] = CPolygon3D::Create(pos, INIT_D3DVEC3, COLOR_WHITE, GAUGE_WIDTH, GAUGE_HEIGHT, CPolygon3D::LEFT_MIDDLE);
			break;
		}

		// テクスチャ設定
		int nIdx = pTexture->Register(m_apFileName[nCntGauge]);
		m_aPolygon3D[nCntGauge]->SetTextureIdx(nIdx);
	}

	return S_OK;
}

//=============================
// 終了処理
//=============================
void CGauge::Uninit(void)
{
	// ゲージの破棄
	for (int nCntGauge = 0; nCntGauge < TYPE_MAX; nCntGauge++)
	{
		// ポリゴン3Dの終了処理
		m_aPolygon3D[nCntGauge]->Uninit();
		m_aPolygon3D[nCntGauge] = NULL;
	}

	// 自身の破棄
	delete this;
}

//=============================
// 更新処理
//=============================
void CGauge::Update(float fResidue, D3DXVECTOR3 pos)
{
	// 位置更新
	m_pos = pos;
	
	// ゲージの幅を変更
	float fWidth = fResidue / (float)m_nMaxGauge * INGAUGE_WIDTH;

	// ゲージの幅の更新
	m_aPolygon3D[TYPE_GAUGE]->SetWidth(fWidth);

	for (int nCntUI = 0; nCntUI < TYPE_MAX; nCntUI++)
	{
		// ポリゴン3Dの更新処理
		m_aPolygon3D[nCntUI]->Update();
	}

}

//=============================
//描画処理
//=============================
void CGauge::Draw(void)
{
	// デバイスの取得
	CRenderer* pRenderer = CManager::GetRenderer();
	LPDIRECT3DDEVICE9 pDevice = pRenderer->GetDevice();

	// ライトをオフにする
	pDevice->SetRenderState(D3DRS_LIGHTING, FALSE);

	// アルファテストを有効にする
	pDevice->SetRenderState(D3DRS_ALPHATESTENABLE, TRUE);	// アルファテストを有効にする
	pDevice->SetRenderState(D3DRS_ALPHAFUNC, D3DCMP_GREATER);	// 比較方法を設定(基準値より大きい場合描画)
	pDevice->SetRenderState(D3DRS_ALPHAREF, 0);	// アルファテストの参照値を設定(この場合、0より大きい場合は描画)

	D3DXMATRIX mtxTrans;	// 計算用マトリックス
	D3DXMATRIX mtxView;		// ビューマトリックスの取得
	D3DXMATRIX mtxGauge;	// ゲージ用マトリックスの格納

	// 親となるマトリックスを設定
	D3DXMatrixIdentity(&m_mtxWorld);

	// ビューマトリックスを取得する
	pDevice->GetTransform(D3DTS_VIEW, &mtxView);

	// ポリゴンをカメラに対して正面に向ける
	D3DXMatrixInverse(&m_mtxWorld, NULL, &mtxView);	//逆行列を求める

	m_mtxWorld._41 = 0.0f;		//マトリックス(行列)の内容
	m_mtxWorld._42 = 0.0f;
	m_mtxWorld._43 = 0.0f;

	// 位置を反映
	D3DXMatrixTranslation(&mtxTrans, m_pos.x, m_pos.y, m_pos.z);
	D3DXMatrixMultiply(&m_mtxWorld, &m_mtxWorld, &mtxTrans);

	// ワールドマトリックスの設定
	pDevice->SetTransform(D3DTS_WORLD, &m_mtxWorld);

	// UIのマトリックス情報を取得
	mtxGauge = m_mtxWorld;

	// ワールドマトリックスの設定
	pDevice->SetTransform(D3DTS_WORLD, &mtxGauge);

	for (int nCntUI = 0; nCntUI < TYPE_MAX; nCntUI++)
	{
		// ポリゴン3Dの描画
		m_aPolygon3D[nCntUI]->Draw(mtxGauge);
	}

	// ライトをオンにする
	pDevice->SetRenderState(D3DRS_LIGHTING, TRUE);

	// アルファテストを無効にする
	pDevice->SetRenderState(D3DRS_ALPHATESTENABLE, FALSE);	// アルファテストを無効にする
	pDevice->SetRenderState(D3DRS_ALPHAFUNC, D3DCMP_ALWAYS);	// 比較方法を設定(条件に関わらず描画)
	pDevice->SetRenderState(D3DRS_ALPHAREF, 0);	// アルファテストの参照値を設定(この場合、0より大きい場合は描画)
}
