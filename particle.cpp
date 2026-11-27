//==========================================
// 
// パーティクル処理[particle.h]
// Author : Kajino Hiyori _Create2026/05/18~
// 
//==========================================
//=============================
// インクルードファイル
//=============================
#include "particle.h"
#include "input.h"
#include "manager.h"
#include "renderer.h"
#include "effect.h"
#include "smoke.h"
#include "debugproc.h"
#include "player_protocol.h"

//=============================
// マクロ定義
//=============================
#define FIREFLOWER_MAX	(1)		// 1フレーム当たりの最大数[花火型]
#define FIREFLOWER_LIFE	(60)	// パーティクルの寿命[花火型]
#define FIREFLOWER_POS	(10.0f)	// 発生位置の設定[花火型]
#define EFFECT_LIFE		(30)	// エフェクトの寿命
#define SPEED_EXPLOSION	(1.5f)	// 爆発速度
#define MOVE_PARTICLE	(10)					// パーティクル移動量のランダム数
#define MOVE_HALF		(MOVE_PARTICLE / 2)		// パーティクル移動量のランダム数
#define MOVE_ADJUST		(1.0f)		// 移動量の値を指定
#define MOVE_MIN		(4.0f)		// 最低限の移動量
#define ANGLE_DOUBLE	(629)		// 角度の最大数(*2)
#define MAX_ANGLE		(314)		// 角度の最大数
#define ANGLE_ADJUST	(100.0f)	// 角度の値を指定
#define CRASH_SIZE		(5.0f)		// 衝突時のエフェクトサイズ

//=============================
// 静的メンバ変数宣言
//=============================
int CParticle::m_nNumAll = 0;	// 総数のクリア

//=============================
// コンストラクタ
//=============================
CParticle::CParticle(CObject::PRIORITY priority) : CObject(priority)
{
	// 値のクリア
	m_nLife = 0;	// パーティクル管理の値をクリア
	m_nMax = 0;  // 1フレーム当たりの最大数をクリア
	m_col = COLOR_WHITE;	// 色指定
	m_type = TYPE_FIREFLOWER;	// 種類
	m_bGravity = false;	// 重力判定
	m_nNumAll++;	// 総数の加算
}

//=============================
// デストラクタ
//=============================
CParticle::~CParticle()
{

}

//=============================
// パーティクル生成処理
//=============================
CParticle* CParticle::Create(D3DXVECTOR3 pos, TYPE type, D3DXCOLOR col, int nLife, bool bGravity)
{
	CParticle* pParticle = NULL;

	if (pParticle == NULL)
	{
		pParticle = new CParticle;
		if (pParticle != NULL)
		{ // インスタンス生成に成功
			// 1フレーム当たりの最大数を設定
			switch (type)
			{
			case TYPE_FIREFLOWER:	// 花火型
				pParticle->m_nMax = FIREFLOWER_MAX;	// 最大数設定
				pParticle->m_nLife = nLife;	// パーティクルの寿命
				pParticle->m_col = col;	// 色指定
				break;

			case TYPE_RANDCOL:	// 色ランダム
				pParticle->m_nMax = FIREFLOWER_MAX;	// 最大数設定
				pParticle->m_nLife = nLife;	// パーティクルの寿命
				pParticle->m_col = col;	// 色指定
				break;

			case TYPE_EXPLOSION:	// 爆発
				pParticle->m_nMax = FIREFLOWER_MAX;	// 最大数設定
				pParticle->m_nLife = nLife;	// パーティクルの寿命
				pParticle->m_col = col;	// 色指定
				break;

			case TYPE_RECOVER:	// 回復
				pParticle->m_nMax = FIREFLOWER_MAX;	// 最大数設定
				pParticle->m_nLife = nLife;	// パーティクルの寿命
				pParticle->m_col = col;	// 色指定
				break;

			case TYPE_SMOKE:	// 煙
				pParticle->m_nMax = FIREFLOWER_MAX;	// 最大数設定
				pParticle->m_nLife = nLife;	// パーティクルの寿命
				pParticle->m_col = col;	// 色指定
				break;

			case TYPE_CRASH:	// 衝突
				pParticle->m_nMax = FIREFLOWER_MAX;	// 最大数設定
				pParticle->m_nLife = nLife;	// パーティクルの寿命
				pParticle->m_col = col;	// 色指定
				break;
			}

			// パーティクルの初期化処理
			pParticle->Init(pos, type);
			pParticle->m_bGravity = bGravity;

			return pParticle;
		}
	}

	// インスタンス生成に失敗
	return NULL;
}

//=============================
// 初期化処理
//=============================
HRESULT CParticle::Init(D3DXVECTOR3 pos, TYPE type)
{
	int nCntEffect = 0;	// エフェクトの用意
	// 設定位置の保存
	m_pos = pos;

	D3DXVECTOR3 posLocal = INIT_D3DVEC3;	// ローカルで位置保存
	m_type = type;	// 種類格納

	SetType(TYPE_PARTICLE);	// テクスチャの設定

	return S_OK;
}

//=============================
// 終了処理
//=============================
void CParticle::Uninit(void)
{
	m_nNumAll--;	// 総数の減算
}

//=============================
// 更新処理
//=============================
void CParticle::Update(void)
{
	m_nLife--;	// 寿命の減少

	CDebugProc* pDebugProc = CManager::GetDebugProc();

	if (m_nLife <= 0)
	{ // 寿命が尽きた
		// 終了処理
		Release();
		return;	// 早期リターン
	}

	D3DXVECTOR3 pos = INIT_D3DVEC3;	// 発生位置の設定
	// エフェクトの用意
	int nCntEffect = 0;	// エフェクト数の計算

	for (int nCntParticle = 0; nCntParticle < MAX_EFFECT; nCntParticle++)
	{
		D3DXCOLOR col = COLOR_WHITE;	// 色指定
		CEffect* pEffect = NULL;		// エフェクト指定

		// 初期化が行われている&&寿命が残っている
		// 位置、移動量設定
		pos = m_pos;
		D3DXVECTOR3 move = INIT_D3DVEC3;	// 移動量の設定
		move.x = (float)(rand() % MOVE_PARTICLE - MOVE_HALF) * SPEED_EXPLOSION;
		move.y = (float)(rand() % MOVE_HALF) * SPEED_EXPLOSION;
		move.z = (float)(rand() % MOVE_PARTICLE - MOVE_HALF) * SPEED_EXPLOSION;

		switch (m_type)
		{
		case TYPE_RANDCOL:	// 色ランダム
			col.r = RAND_COLOR;
			col.g = RAND_COLOR;
			col.b = RAND_COLOR;
			col.a = 1.0f;
			CEffect::Create(pos, move, col, CEffect::TYPE_001, EFFECT_LIFE, m_bGravity);
			break;

		case TYPE_EXPLOSION:	// 爆発
			col = m_col;
			CEffect::Create(pos, move, col, CEffect::TYPE_000, EFFECT_LIFE, m_bGravity);
			break;

		case TYPE_RECOVER:	// 回復
			col = m_col;
			CEffect::Create(pos, move, col, CEffect::TYPE_002, EFFECT_LIFE, m_bGravity);
			break;

		case TYPE_SMOKE:	// 煙
			// 色に応じた煙
			CSmoke::Create(m_pos, move, m_col);
			// 灰色の煙
			pos = m_pos;
			move = INIT_D3DVEC3;	// 移動量の設定
			move.x = sinf((float)((rand() % 628) - 314) / 100.0f);
			move.y = (rand() % SMOKE_MOVEY + SMOKE_MOVEYNIM);
			move.z = cosf((rand() % 628 - 314) / 100.0f);
			CSmoke::Create(m_pos, move, COLOR_OVERHEAT);
			break;

		case TYPE_CRASH:	// 衝突
			col = m_col;
			pEffect = CEffect::Create(pos, move, col, CEffect::TYPE_002, EFFECT_LIFE, m_bGravity);
			pEffect->SetSize(CRASH_SIZE);
			break;

		default:
			col = m_col;
			CEffect::Create(pos, move, col, CEffect::TYPE_000, EFFECT_LIFE, m_bGravity);
			break;
		}
		
		nCntEffect++;	// 1フレーム当たりの生成数をカウント

		if (nCntEffect > m_nMax)
		{ // 規定値を越えたら処理を抜ける
			break;
		}
	}
}

//=============================
// 描画処理
//=============================
void CParticle::Draw(void)
{

}
