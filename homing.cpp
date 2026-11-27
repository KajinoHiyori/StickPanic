//========================================================
// 
// ホーミング処理[homing.cpp]
// Author : Kajino Hiyori _Create2026/07/09
//
//========================================================
//=============================
// インクルードファイル
//=============================
#include "homing.h"
#include "renderer.h"
#include "manager.h"
#include "texture.h"
#include "polygon3D.h"

//=============================
// マクロ定義
//=============================
#define HOMINGSIZE_RATE	(0.15f)		// ホーミングの拡大率
#define HOMING_WIDTH	(123.0f * HOMINGSIZE_RATE)	// 幅
#define HOMING_HEIGHT	(HOMING_WIDTH)	// 高さ

//=============================
// 静的メンバ変数宣言
//=============================
const char* CHoming::m_pFileName =	// テクスチャ名
{
	"data\\TEXTURE\\homing.png",
};

//=============================
// コンストラクタ
//=============================
CHoming::CHoming()
{
	// 初期化
	m_pos = INIT_D3DVEC3;	// 位置
	m_pPolygon3D = NULL;	// ポリゴン3D情報
	m_col = COLOR_WHITE;	// ホーミング色
}

//=============================
// デストラクタ
//=============================
CHoming::~CHoming()
{

}

//=============================
// ホーミング生成処理
//=============================
CHoming* CHoming::Create(D3DXVECTOR3 pos, D3DXCOLOR col)
{
	CHoming* pHoming = NULL;
	if (pHoming == NULL)
	{
		pHoming = new CHoming;
		if (pHoming != NULL)
		{ // インスタンス生成に成功
			pHoming->Init(pos, col);
			return pHoming;
		}
	}
	return NULL;	// インスタンス生成に失敗
}

//=============================
// 初期化処理
//=============================
HRESULT CHoming::Init(D3DXVECTOR3 pos, D3DXCOLOR col)
{
	// テクスチャ情報取得
	CTexture* pTexture = CManager::GetTexture();

	// 値設定
	m_pos = INIT_D3DVEC3;
	m_col = col;
	
	// ポリゴン生成
	m_pPolygon3D = CPolygon3D::Create(pos, INIT_D3DVEC3, m_col, HOMING_WIDTH, HOMING_HEIGHT);
	
	// テクスチャ設定
	int nIdx = pTexture->Register(m_pFileName);
	m_pPolygon3D->SetTextureIdx(nIdx);

	return S_OK;
}

//=============================
// 終了処理
//=============================
void CHoming::Uninit(void)
{
	// ポリゴン3Dの終了処理
	m_pPolygon3D->Uninit();
	m_pPolygon3D = NULL;

	// 自身の破棄
	delete this;
}

//=============================
// 更新処理
//=============================
void CHoming::Update(D3DXVECTOR3 pos)
{
	// 位置更新
	m_pos = pos;
	
	// ポリゴン3Dの更新処理
	m_pPolygon3D->Update();
}

//=============================
//描画処理
//=============================
void CHoming::Draw(void)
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
	D3DXMATRIX mtxHoming;	// ホーミング用マトリックスの格納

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
	mtxHoming = m_mtxWorld;

	// ワールドマトリックスの設定
	pDevice->SetTransform(D3DTS_WORLD, &mtxHoming);

	// ポリゴン3Dの描画
	m_pPolygon3D->Draw(mtxHoming);

	// ライトをオンにする
	pDevice->SetRenderState(D3DRS_LIGHTING, TRUE);

	// アルファテストを無効にする
	pDevice->SetRenderState(D3DRS_ALPHATESTENABLE, FALSE);	// アルファテストを無効にする
	pDevice->SetRenderState(D3DRS_ALPHAFUNC, D3DCMP_ALWAYS);	// 比較方法を設定(条件に関わらず描画)
	pDevice->SetRenderState(D3DRS_ALPHAREF, 0);	// アルファテストの参照値を設定(この場合、0より大きい場合は描画)
}
