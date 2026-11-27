//========================================================
// 
// 飾り付け処理[decoration.cpp]
// Author : Kajino Hiyori _Create2026/08/30
//
//========================================================
//=============================
// インクルードファイル
//=============================
#include "main.h"
#include "decoration.h"
#include "leftplayer.h"
#include "rightplayer.h"
#include "enemy.h"
#include "camera.h"
#include "input.h"
#include "color.h"
#include "debugproc.h"
#include "renderer.h"
#include "manager.h"
#include "texture.h"
#include "ObjectX.h"
#include "meshfield.h"
#include "textreader.h"
#include "scene.h"
#include "title.h"
#include "tutorial.h"
#include "game.h"
#include "result.h"
#include "ranking.h"
#include "credit.h"
#include "particle.h"
#include "input.h"

//=============================
// マクロ定義
//=============================
#define COLOR_NORMALIZE	(0.25f)	// 色の正規化
#define AREA_WIDTH		(15)			// エリア横幅
#define AREA_DEPTH		(15)			// エリア奥幅
#define MAX_AREA		(AREA_WIDTH * AREA_DEPTH)		// ランダム生成時の設置範囲
#define AREA_SIZE		(400.0f)	// エリアサイズ
#define START_X			(-3000.0f)	// X開始位置
#define START_Z			(-3000.0f)	// Z開始位置
#define PLAYER_AREA		((AREA_WIDTH * AREA_DEPTH) / 2)		// プレイヤーエリア
#define APPEAR_Y		(500.0f)	// 生成位置
#define SPEED_RAND		(10)		// 速度ランダム値
#define SPEED_NORMALIZE	(0.5f)		// 速度正規化

//=============================
// 静的メンバ変数宣言
//=============================
const char* CDecoration::m_apFileName[] =
{
	"data\\MODEL\\decoration\\decoration000.x",	// ボール[0]
};
int CDecoration::m_nNumAll = 0;	// 総数

//=============================
// コンストラクタ
//=============================
CDecoration::CDecoration(CObject::PRIORITY priority) : CObjectX(priority)
{
	// 値のクリア
	m_type = TYPE_NONE;	// 種類
	m_move = INIT_D3DVEC3;	// 移動量
	m_nNumAll++;
}

//=============================
// デストラクタ
//=============================
CDecoration::~CDecoration()
{

}

//=============================
// アイテム生成処理
//=============================
CDecoration* CDecoration::Create(D3DXVECTOR3 pos, D3DXVECTOR3 rot, TYPE type)
{
	CDecoration* pDecoration = NULL;	// オブジェクトへのポインタを用意
	if (pDecoration == NULL)
	{ // NULLが設定できている場合
		pDecoration = new CDecoration;
		if (pDecoration != NULL)
		{ // インスタンス生成に成功した場合
			// 初期化処理
			pDecoration->Init(pos, rot, type);

			return pDecoration;
		}
	}
	// インスタンス生成に失敗
	return NULL;
}

//=============================
// 初期化処理
//=============================
HRESULT CDecoration::Init(D3DXVECTOR3 pos, D3DXVECTOR3 rot, TYPE type)
{
	// モデルを用意
	CObjectX::Init(pos, rot, m_apFileName[type]);
	m_type = type;
	// 種類設定
	SetType(TYPE_DECORATION);
	// 色設定
	CObjectX::SetColor(CObjectX::COLORTYPE_CHANGE, SetColor());
	m_move.x = (float)(rand() % SPEED_RAND) * SPEED_NORMALIZE;
	m_move.y = (float)(rand() % SPEED_RAND) * SPEED_NORMALIZE;
	m_move.z = (float)(rand() % SPEED_RAND) * SPEED_NORMALIZE;

	return S_OK;
}

//=============================
// 終了処理
//=============================
void CDecoration::Uninit(void)
{
	// オブジェクト破棄
	CObjectX::Uninit();
	m_nNumAll--;
}

//=============================
// 更新処理
//=============================
void CDecoration::Update(void)
{
	// シーン情報を取得
	CScene::MODE mode = CManager::GetMode();

	// シーンごとに処理を分割
	switch (mode)
	{
	case CScene::MODE_TITLE:	// タイトル

		break;

	case CScene::MODE_TUTORIAL:	// チュートリアル
	
		break;

	case CScene::MODE_GAME:		// ゲーム

		break;

	case CScene::MODE_RESULT:	// リザルト
		// リザルト処理
		UpdateResult();
		break;

	case CScene::MODE_RANKING:	// ランキング
		// ランキング処理
		UpdateRanking();
		break;

	case CScene::MODE_CREDIT:	// クレジット
		break;
	}
}

//=============================
// 描画処理
//=============================
void CDecoration::Draw(void)
{
	// アイテムの描画
	CObjectX::Draw();
}

//=============================
// ランダムでオブジェクトを配置
//=============================
void CDecoration::RandomGenerator(void)
{
	// カウンター加算
	{
		for (int nDepth = 0; nDepth < AREA_DEPTH; nDepth++)
		{
			for (int nWidth = 0; nWidth < AREA_WIDTH; nWidth++)
			{
				if (nDepth * AREA_WIDTH + nWidth == PLAYER_AREA)
				{ // プレイヤーエリアには生成しない
					continue;
				}
				D3DXVECTOR3 pos = INIT_D3DVEC3;
				float fWidth = (rand() % (int)AREA_SIZE) + (nWidth * AREA_SIZE) + START_X;
				float fDepth = (rand() % (int)AREA_SIZE) + (nDepth * AREA_SIZE) + START_Z;
				pos.x = fWidth;
				pos.y = APPEAR_Y;
				pos.z = fDepth;
				CDecoration::Create(pos, INIT_D3DVEC3, CDecoration::TYPE_BALL);
				continue;
			}
		}
	}
}

//=============================
// 色指定処理
//=============================
D3DXCOLOR CDecoration::SetColor(void)
{
	D3DXCOLOR col = COLOR_WHITE;
	col.r = RAND_COLOR + COLOR_NORMALIZE;
	if (col.r >= 1.0f)
	{
		col.r = 1.0f;
	}
	col.g = RAND_COLOR + COLOR_NORMALIZE;
	if (col.g >= 1.0f)
	{
		col.g = 1.0f;
	}
	col.b = RAND_COLOR + COLOR_NORMALIZE;
	if (col.b >= 1.0f)
	{
		col.b = 1.0f;
	}
	return col;
}

//=============================
// リザルト処理
//=============================
void CDecoration::UpdateResult(void)
{
	D3DXVECTOR3 pos = CObjectX::GetPosition();

	// 重力
	m_move.y -= GRAVITY;
	pos += m_move;

	// メッシュとの判定
	float fHeight = static_cast<CResult*>(CManager::GetScene())->GetMeshField()->GetHeight(pos);

	if (fHeight >= pos.y)
	{ // 下回ったら移動方向反転
		pos.y = fHeight;
		m_move *= -1.0f;
	}

	// 位置更新
	CObjectX::SetPosition(pos);
}

//=============================
// ランキング処理
//=============================
void CDecoration::UpdateRanking(void)
{
	D3DXVECTOR3 pos = CObjectX::GetPosition();

	// 重力
	m_move.y -= GRAVITY;
	pos += m_move;

	// メッシュとの判定
	float fHeight = static_cast<CRanking*>(CManager::GetScene())->GetMeshField()->GetHeight(pos);

	if (fHeight >= pos.y)
	{ // 下回ったら移動方向反転
		pos.y = fHeight;
		m_move *= -1.0f;
	}

	// 位置更新
	CObjectX::SetPosition(pos);
}

//=============================
// クレジット処理
//=============================
void CDecoration::UpdateCredit(void)
{
	D3DXVECTOR3 pos = CObjectX::GetPosition();

	// 重力
	m_move.y -= GRAVITY;
	pos += m_move;

	// メッシュとの判定
	float fHeight = static_cast<CCredit*>(CManager::GetScene())->GetMeshField()->GetHeight(pos);

	if (fHeight >= pos.y)
	{ // 下回ったら移動方向反転
		pos.y = fHeight;
		m_move *= -1.0f;
	}

	// 位置更新
	CObjectX::SetPosition(pos);
}
