//==========================================
// 
// プレイヤー間のポリゴン処理[triangle.cpp]
// Author : Kajino Hiyori _Create2026/06/09
// 
//==========================================
//=============================
// インクルードファイル
//=============================
#include "triangle.h"
#include "leftplayer.h"
#include "rightplayer.h"
#include "baseplayer.h"
#include "manager.h"
#include "renderer.h"
#include "debugproc.h"
#include "scene.h"
#include "title.h"
#include "tutorial.h"
#include "game.h"
#include "result.h"
#include "ranking.h"
#include "credit.h"
#include "enemy.h"
#include "obsculate.h"
#include "item.h"
#include "particle.h"
#include "input.h"
#include "effect.h"
#include <cstdlib>	// 絶対値計算

//=============================
// マクロ定義
//=============================
#define NORMAL				(D3DXVECTOR3(0.0f, 1.0f, 0.0f))	// 基本の法線
#define CHANGE_Y			(52.0f)	// 三角形の高度を上げる
#define ENEMY_PARTICLE		(100)	// 敵を倒した際のパーティクル継続時間
#define RADIUS_ADD			(MUL_SPEED)	// 半径の加算値
#define RADIUS_MIN			(100.0f)	// 最低半径
#define ROTATE				(0.015f)	// 回転速度
#define MUL_SPEED			(5.5f)	// 加速度の乗算
#define SPEED				(2.0f)	// 移動速度
#define MOVE_PARTICLE		(10)					// パーティクル移動量のランダム数
#define MOVE_HALF			(MOVE_PARTICLE / 2)		// パーティクル移動量のランダム数
#define SPEED_EXPLOSION		(1.5f)	// 爆発速度
#define LIFE_LIGHTNING		(3)		// ライトニングエフェクトのランダム化
#define SIZE_01				(3000.0f)	// 三角形Lv1[攻撃力最小]
#define SIZE_02				(1500.0f)	// 三角形Lv2[攻撃力デフォルト]
#define SIZE_03				(800.0f)	// 三角形Lv3[攻撃力最大]
#define ALPHALEVEL_01		(0.25f)		// アルファ値Lv1[攻撃力最小]
#define ALPHALEVEL_02		(0.5f)		// アルファ値Lv2[攻撃力デフォルト]
#define ALPHALEVEL_03		(1.0f)		// アルファ値Lv3[攻撃力最大]
#define LEVEL_01_MUL		(1)			// 攻撃力の乗算値Lv1
#define LEVEL_02_MUL		(2)			// 攻撃力の乗算値Lv2
#define LEVEL_03_MUL		(3)			// 攻撃力の乗算値Lv3
#define DAMAGE_ITEM			(1)			// アイテムへのダメージ
#define DAMAGE_MIN			(2)			// 最小ダメージ
#define DAMAGE_MAX			(5)			// 最大ダメージ
#define WALL_HEIGHT			(100.0f)	// 壁演出の高度
#define WALL_HEIGHT_MORE	(200.0f)	// 壁演出の高度

//=============================
// コンストラクタ
//=============================
CTriangle::CTriangle(CObject::PRIORITY priority) : CObject(priority)
{
	// 値のクリア
	m_pos = INIT_D3DVEC3;
	m_rot = INIT_D3DVEC3;
	m_posLeft = INIT_D3DVEC3;		// Lプレイヤーの位置
	m_posRight = INIT_D3DVEC3;		// Rプレイヤーの位置
	m_posBase = INIT_D3DVEC3;		// ベースプレイヤーの位置
	m_posCentroid = INIT_D3DVEC3;	// 三角形の重心
	m_posVertical = INIT_D3DVEC3;	// 三角形の垂線[LRの中点]
	m_colLeft = COLOR_WHITE;		// Lプレイヤーの色
	m_colRight = COLOR_WHITE;		// Rプレイヤーの色
	m_colBase = COLOR_WHITE;		// ベースプレイヤーの色
	m_pVtxBuff = NULL;		// 頂点バッファ
	m_nIdxTexture = -1;		// テクスチャのインデックスを格納
	m_bCrossProduct = true;	// 外積判定の切り替え
	memset(&m_aInfo[0], 0, sizeof m_aInfo);			// 設定情報[2]
	memset(&m_aAttackCounter[0], 0, sizeof m_aAttackCounter);	// 攻撃までの時間[TYPE_BOMB1の場合]
	m_fArea = 0.0f;	// 面積
	m_fAlpha = 0.0f;	// 透明度
	m_nAttackMul = 0;	// 攻撃力乗算値
	m_bCollision = false;
	m_pFrame = NULL;	// 三角形縁情報
}

//=============================
// デストラクタ
//=============================
CTriangle::~CTriangle()
{

}

//=============================
// 3Dポリゴン生成
//=============================
CTriangle* CTriangle::Create(D3DXVECTOR3 posLeft, D3DXVECTOR3 posRight, D3DXVECTOR3 posBase)
{
	CTriangle* pTriangle = NULL;	// オブジェクトへのポインタを用意
	if (pTriangle == NULL)
	{ // NULLが設定できている場合
		pTriangle = new CTriangle;
		if (pTriangle != NULL)
		{ // インスタンス生成に成功した場合
			// 初期化処理
			pTriangle->Init(posLeft, posRight, posBase);

			// 種類設定
			pTriangle->SetType(TYPE_TRIANGLE);
			
			return pTriangle;
		}
	}
	// インスタンス生成に失敗
	return NULL;
}

//=============================
// 初期化処理
//=============================
HRESULT CTriangle::Init(D3DXVECTOR3 posLeft, D3DXVECTOR3 posRight, D3DXVECTOR3 posBase)
{
	// デバイスの取得
	CRenderer* pRenderer = CManager::GetRenderer();
	LPDIRECT3DDEVICE9 pDevice = pRenderer->GetDevice();

	// テクスチャの設定
	m_nIdxTexture = -1;

	// 初期化
	m_posLeft = posLeft;
	m_posRight = posRight;
	m_posBase = posBase;
	// 重心を求める
	m_posCentroid.x = (posLeft.x + posRight.x + posBase.x) / 3.0f;
	m_posCentroid.z = (posLeft.z + posRight.z + posBase.z) / 3.0f;
	m_posVertical = (posLeft - posRight) * 0.5f;	// 垂線の座標
	m_colLeft = COLOR_GREENENEMY;
	m_colRight = COLOR_GREENENEMY;
	m_colBase = COLOR_WHITE;

	// 頂点バッファの生成
	pDevice->CreateVertexBuffer(sizeof(VERTEX_3D) * 3, D3DUSAGE_WRITEONLY, FVF_VERTEX_3D, D3DPOOL_MANAGED, &m_pVtxBuff, NULL);

	// 面積の更新
	SetArea();

	// アルファ値変更
	m_colLeft.a = m_fAlpha;
	m_colRight.a = m_fAlpha;
	m_colBase.a = m_fAlpha;

	// 情報のクリア
	m_aInfo[0] = INFO_NONE;
	m_aInfo[1] = INFO_NONE;

	// 頂点情報の更新
	SetVtx();

	// フレーム用意
	m_pFrame = CTriangleFrame::Create(posLeft, posRight, posBase);

	return S_OK;
}

//=============================
// 終了処理
//=============================
void CTriangle::Uninit(void)
{
	// 頂点バッファの破棄
	if (m_pVtxBuff != NULL)
	{
		m_pVtxBuff->Release();
		m_pVtxBuff = NULL;
	}

	// フレーム破棄
	m_pFrame = NULL;
}

//=============================
// 更新処理
//=============================
void CTriangle::Update(void)
{
	// シーン情報
	CScene::MODE mode = CManager::GetMode();
	m_bCollision = false;	// 敵情報をクリア
	m_typeOld = m_type;	// 過去情報の保存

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

		break;

	case CScene::MODE_RANKING:	// ランキング
		break;

	case CScene::MODE_CREDIT:	// クレジット
		break;
	}
	m_posVertical = (m_posLeft + m_posRight) * 0.5f;	// 垂線の座標

	CDebugProc* pDebug = CManager::GetDebugProc();
	pDebug->Print("triangleType %d\n", m_type);
}

//=============================
// 描画処理
//=============================
void CTriangle::Draw(void)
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
	// 向きから反映しないと回転軸がずれる
	// YawはY軸、PitchはX軸(高度)、RollはZ軸を表すため、変数の指定に注意
	D3DXMatrixRotationYawPitchRoll(&mtxRot, m_rot.y, m_rot.x, m_rot.z);
	D3DXMatrixMultiply(&m_mtxWorld, &m_mtxWorld, &mtxRot);
	
	// 位置を反映
	D3DXMatrixTranslation(&mtxTrans, m_pos.x, m_pos.y, m_pos.z);
	D3DXMatrixMultiply(&m_mtxWorld, &m_mtxWorld, &mtxTrans);

	// ワールドマトリックスの設定
	pDevice->SetTransform(D3DTS_WORLD, &m_mtxWorld);

	// 頂点バッファをデータストリームに設定
	pDevice->SetStreamSource(0, m_pVtxBuff, 0, sizeof(VERTEX_3D));

	// 頂点フォーマットの設定
	pDevice->SetFVF(FVF_VERTEX_3D);

	// テクスチャの設定
	pDevice->SetTexture(0, NULL);

	// カリングをオフにする
	pDevice->SetRenderState(D3DRS_CULLMODE, D3DCULL_NONE);
	
	// ポリゴンの描画
	pDevice->DrawPrimitive(D3DPT_TRIANGLESTRIP, 0, 1);

	// カリングを元に戻す
	pDevice->SetRenderState(D3DRS_CULLMODE, D3DCULL_CCW);
}

//=============================
// 判定切り替え処理処理
//=============================
void CTriangle::SetCollision(int nIdx, INFO info, int nCounter)
{
	// 情報設定
	m_aInfo[nIdx] = info;
	m_aAttackCounter[nIdx] = nCounter;

	// 各設定に基づいて攻撃種類を変更
	if (m_aInfo[0] == INFO_NONE && m_aInfo[1] == INFO_NONE)
	{ // TYPE_N_N
		m_type = TYPE_N_N;
		m_pFrame->SetWallEffect(m_colLeft, CTriangleFrame::WALLSTATE_DOWN, 0.0f);
	}
	else if (m_aInfo[0] == INFO_GREEN && m_aInfo[1] == INFO_GREEN)
	{ //TYPE_G_G
		m_type = TYPE_G_G;
		m_pFrame->SetWallEffect(COLOR_GREENENEMY, CTriangleFrame::WALLSTATE_UP, WALL_HEIGHT_MORE);
	}
	else if (m_aInfo[0] == INFO_VIOLET && m_aInfo[1] == INFO_VIOLET)
	{ // TYPE_V_V
		m_type = TYPE_V_V;
		m_pFrame->SetWallEffect(COLOR_VIOLETENEMY, CTriangleFrame::WALLSTATE_UP, WALL_HEIGHT_MORE);
	}
	else if ((m_aInfo[0] == INFO_GREEN && m_aInfo[1] == INFO_NONE) || (m_aInfo[0] == INFO_NONE && m_aInfo[1] == INFO_GREEN))
	{ // TYPE_G_N
		m_type = TYPE_G_N;
		if (m_pFrame->GetWallState() == CTriangleFrame::WALLSTATE_UP)
		{
			m_pFrame->SetWallEffect(COLOR_GREENENEMY, CTriangleFrame::WALLSTATE_DOWN, WALL_HEIGHT);
		}
		else
		{
			m_pFrame->SetWallEffect(COLOR_GREENENEMY, CTriangleFrame::WALLSTATE_UP, WALL_HEIGHT);
		}
	}
	else if ((m_aInfo[0] == INFO_GREEN && m_aInfo[1] == INFO_VIOLET) || (m_aInfo[0] == INFO_VIOLET && m_aInfo[1] == INFO_GREEN))
	{ // TYPE_G_V
		return;	// ERROR
	}
	else if ((m_aInfo[0] == INFO_VIOLET && m_aInfo[1] == INFO_NONE) || (m_aInfo[0] == INFO_NONE && m_aInfo[1] == INFO_VIOLET))
	{ // TYPE_V_N
		m_type = TYPE_V_N;
		if (m_pFrame->GetWallState() == CTriangleFrame::WALLSTATE_UP)
		{
			m_pFrame->SetWallEffect(COLOR_VIOLETENEMY, CTriangleFrame::WALLSTATE_DOWN, WALL_HEIGHT);
		}
		else
		{
			m_pFrame->SetWallEffect(COLOR_VIOLETENEMY, CTriangleFrame::WALLSTATE_UP, WALL_HEIGHT);
		}
	}
}

//=============================
// レベル設定処理
//=============================
void CTriangle::SetLevel(void)
{
	// 面積に応じて色を変更
	if (m_fArea > SIZE_01)
	{ // Level01
		m_fAlpha = ALPHALEVEL_01;
		m_nAttackMul = LEVEL_01_MUL;
	}
	else if (m_fArea > SIZE_02)
	{ // Level02
		m_fAlpha = ALPHALEVEL_02;
		m_nAttackMul = LEVEL_02_MUL;
	}
	else
	{ // level03
		m_fAlpha = ALPHALEVEL_03;
		m_nAttackMul = LEVEL_03_MUL;
	}

	// 色の変更
	SetColor();
}

//=============================
// 他のオブジェクトとの当たり判定
//=============================
bool CTriangle::CollisionOther(void)
{
	// デバッグ情報
	CDebugProc* pDebugProc = CManager::GetDebugProc();
	bool bCollision = false;

	// オブジェクト情報
	CObsculate* pObsculate = NULL;	// 障害物型
	CEnemy* pEnemy = NULL;			// 敵型
	CItem* pItem = NULL;			// アイテム型

	// シーン情報取得
	CScene* pScene = CManager::GetScene();
	CGame* pGame = NULL;
	CLeftPlayer* pLeftPlayer = NULL;
	CRightPlayer* pRightPlayer = NULL;

	// シーンに合わせて切り替え
	switch (CManager::GetMode())
	{
	case CScene::MODE_TITLE:	// タイトル
		return bCollision;
		break;

	case CScene::MODE_TUTORIAL:	// チュートリアル
		pLeftPlayer = static_cast<CTutorial*>(CManager::GetScene())->GetLeftPlayer();
		pRightPlayer = static_cast<CTutorial*>(CManager::GetScene())->GetRightPlayer();
		break;

	case CScene::MODE_GAME:	// ゲーム
		pGame = static_cast<CGame*>(pScene);
		pLeftPlayer = pGame->GetLeftPlayer();
		pRightPlayer = pGame->GetRightPlayer();
		break;

	case CScene::MODE_RESULT:	// リザルト
		return bCollision;
		break;
	}

	// 外積判定の切り替え
	D3DXVECTOR3 vecBaseLine = m_posRight - m_posLeft;	// ベースに対する境界線ベクトル
	D3DXVECTOR3 vecToBase = m_posBase - m_posLeft;	// ベースに対するベクトル
	if ((vecBaseLine.z * vecToBase.x) - (vecBaseLine.x * vecToBase.z) > 0.0f)
	{
		m_bCrossProduct = true;
	}
	else if ((vecBaseLine.z * vecToBase.x) - (vecBaseLine.x * vecToBase.z) < 0.0f)
	{
		m_bCrossProduct = false;
	}

	//	攻撃カウンターの減算
	for (int nCntPlayer = 0; nCntPlayer < NUM_PLAYABLEPLAYER; nCntPlayer++)
	{
		m_aAttackCounter[nCntPlayer]--;
		if (m_aAttackCounter[nCntPlayer] < 0)
		{ // 0を下回った場合0に戻す
			m_aAttackCounter[nCntPlayer] = 0;
		}
	}

	// オブジェクトとの当たり判定
	for (int nCntPriority = 0; nCntPriority < MAX_PRIORITY; nCntPriority++)
	{ // オブジェクト取得
		CObject* pObject = GetTop(nCntPriority);	// 先頭アドレスを取得

		while (pObject != NULL)
		{ // 次のオブジェクトがある限りループ
			
			CObject* pObjectNext = pObject->GetNext();	// 次のオブジェクトへのポインタを設定
			pObsculate = NULL;	// クリア
			pEnemy = NULL;		// クリア

			// 対象が障害物の場合
			if (pObject->GetType() == CObject::TYPE_OBSCURATE)
			{
				// 障害物型にダウンキャスト
				pObsculate = static_cast<CObsculate*>(pObject);
				D3DXVECTOR3 posObsculate = pObsculate->GetPosition();
				
				// デフォルトの色に設定
				pObsculate->SetColor(CObsculate::COLORTYPE_DEFAULT);

				// 外積判定
				bool bCross = CrossCollision(posObsculate);
				if (bCross == true)
				{ // 範囲内
#if 0
					if ((m_aType[0] == TYPE_BOMB1 && m_aAttackCounter[0] <= 0) || (m_aType[1] == TYPE_BOMB1 && m_aAttackCounter[1] <= 0))
					{ // ソロボムの場合
						// 三角形の面積に応じて爆破時の巻き込み範囲を変更
						if (m_fArea < LEVEL_01)
						{
							pObsculate->Explosion(EXPLOSION1_RADIUS * LEVEL_01_MUL);
						}
						else if (m_fArea < LEVEL_02)
						{
							pObsculate->Explosion(EXPLOSION1_RADIUS * LEVEL_02_MUL);
						}
						else
						{
							pObsculate->Explosion(EXPLOSION1_RADIUS * LEVEL_03_MUL);
						}
						
						// プレイヤーのモーション切り替え
						if (m_aType[0] == TYPE_BOMB1)
						{ // 左が攻撃状態
							pLeftPlayer->SetMotion(CLeftPlayer::MOTIONTYPE_LIGHTNING, true, FRAME);
						}
						else
						{ // 右が攻撃状態
							pRightPlayer->SetMotion(CRightPlayer::MOTIONTYPE_LIGHTNING, true, FRAME);
						}
					}
					else if (m_aType[0] == TYPE_BOMB2 && m_aAttackCounter[0] <= 0 && m_aType[1] == TYPE_BOMB2 && m_aAttackCounter[1] <= 0)
					{ // ペアボムの場合
						// 三角形の面積に応じて爆破時の巻き込み範囲を変更
						if (m_fArea < LEVEL_01)
						{
							pObsculate->Explosion(EXPLOSION2_RADIUS * LEVEL_01_MUL);
						}
						else if (m_fArea < LEVEL_02)
						{
							pObsculate->Explosion(EXPLOSION2_RADIUS * LEVEL_02_MUL);
						}
						else
						{
							pObsculate->Explosion(EXPLOSION2_RADIUS* LEVEL_03_MUL);
						}
						pLeftPlayer->SetMotion(CLeftPlayer::MOTIONTYPE_LIGHTNING, true, FRAME);
						pRightPlayer->SetMotion(CRightPlayer::MOTIONTYPE_LIGHTNING, true, FRAME);
					}
					else
					{ // 範囲内に存在
						pObsculate->SetJump();	// オブジェクトのジャンプを設定
						pObsculate->SetColor(CObsculate::COLORTYPE_CHANGE, COLOR_RED);	// 色を変更
					}
#endif
					bCollision = true;
					pObject = pObjectNext;	// 次のポインタに進める
					continue;
				}
				else
				{ // 範囲外
					pObject = pObjectNext;	// 次のポインタに進める
					continue;
				}
			}

			// 対象が敵の場合
			if (pObject->GetType() == CObject::TYPE_ENEMY)
			{ 
				// 敵型にダウンキャスト
				CEnemy* pEnemy = static_cast<CEnemy*>(pObject);
				D3DXVECTOR3 posEnemy = pEnemy->GetPosition();
				D3DXVECTOR3 vecLine = INIT_D3DVEC3;	// 境界線ベクトル
				D3DXVECTOR3 vecToPos = INIT_D3DVEC3;	// 対象物へのベクトル

				// 外積判定
				bool bCross = CrossCollision(posEnemy);
				// 面との当たり判定
				float fHeight = CollisionSurface(posEnemy);

				if ((bCross == true && fHeight > posEnemy.y && CManager::GetMode() == CScene::MODE_TUTORIAL) 
					|| (bCross == true && CManager::GetMode() == CScene::MODE_GAME))
				{ // 範囲内
					CollisionEnemy(pEnemy, pLeftPlayer, pRightPlayer);
				}
				else
				{ // 範囲外
					pEnemy->SetHoming(false);
					pObject = pObjectNext;	// 次のポインタに進める
					continue;
				}
			}

			// 対象がアイテムの場合
			if (pObject->GetType() == CObject::TYPE_ITEM)
			{
				CItem* pItem = static_cast<CItem*>(pObject);	// アイテム型にキャスト
				D3DXVECTOR3 posItem = pItem->GetPosition();
				
				// 外積判定
				bool bCross = CrossCollision(posItem);
				
				// 面との当たり判定
				float fHeight = CollisionSurface(posItem);

				if (bCross == true && fHeight > posItem.y)
				{ // 範囲内&&高度が面以下
					pItem->DisLife(DAMAGE_ITEM);	// アイテムの寿命を削る
					bCollision = true;
					pObject = pObjectNext;	// 次のポインタに進める
					continue;
				}
				else
				{ // 範囲外
					pObject = pObjectNext;	// 次のポインタに進める
					continue;
				}
			}

			pObject = pObjectNext;	// 次のポインタに進める
		}
	}
	return bCollision;
}

//=============================
// 敵との判定
//=============================
void CTriangle::CollisionEnemy(CEnemy* pEnemy, CLeftPlayer* pLeftPlayer, CRightPlayer* pRightPlayer)
{
	D3DXVECTOR3 move = INIT_D3DVEC3;	// 移動量のランダム化
	
	// 攻撃種類ごとにダメージ変動
	int nDamage = 0;	// ダメージを加算
	switch (m_type)
	{
	case TYPE_N_N:
		nDamage += DAMAGE_ITEM;	// 小ダメージ加算
		break;

	case TYPE_G_N:
		// 紫の敵に小ダメージ
		if (pEnemy->GetColorType() == CEnemy::COLORTYPE_VIOLET)
		{
			nDamage += DAMAGE_MIN * m_nAttackMul;
		}
		else
		{
			nDamage += DAMAGE_ITEM;	// 小ダメージ加算
		}
		break;

	case TYPE_G_V:
		// 敵の種類に関わらずダメージ
		if (pEnemy->GetColorType() == CEnemy::COLORTYPE_VIOLET)
		{
			nDamage += DAMAGE_MIN * m_nAttackMul;
		}
		else if (pEnemy->GetColorType() == CEnemy::COLORTYPE_GREEN)
		{
			nDamage += DAMAGE_MIN * m_nAttackMul;
		}
		break;

	case TYPE_G_G:
		// 紫の敵に大ダメージ
		if (pEnemy->GetColorType() == CEnemy::COLORTYPE_VIOLET)
		{
			nDamage += DAMAGE_MAX * m_nAttackMul;
		}
		else
		{
			nDamage += DAMAGE_ITEM;	// 小ダメージ加算
		}
		break;

	case TYPE_V_N:
		// 緑の敵に小ダメージ
		if (pEnemy->GetColorType() == CEnemy::COLORTYPE_GREEN)
		{
			nDamage += DAMAGE_MIN * m_nAttackMul;
		}
		else
		{
			nDamage += DAMAGE_ITEM;	// 小ダメージ加算
		}
		break;

	case TYPE_V_V:
		// 緑の敵に大ダメージ
		if (pEnemy->GetColorType() == CEnemy::COLORTYPE_GREEN)
		{
			nDamage += DAMAGE_MAX * m_nAttackMul;
		}
		else
		{
			nDamage += DAMAGE_ITEM;	// 小ダメージ加算
		}
		break;
	}

	// ダメージの合算値を与える
	if (nDamage > 1)
	{ // ダメージ状態の無敵を貫通して攻撃
		if (pEnemy->GetColorType() == CEnemy::COLORTYPE_GREEN)
		{
			pEnemy->DisLife(nDamage, CEnemy::DAMAGETYPE_VIOLET, true);
		}
		if (pEnemy->GetColorType() == CEnemy::COLORTYPE_VIOLET)
		{
			pEnemy->DisLife(nDamage, CEnemy::DAMAGETYPE_GREEN, true);
		}
	}
	else if (nDamage == 1)
	{ // ダメージ状態の無敵を貫通しない攻撃
		if (pEnemy->GetColorType() == CEnemy::COLORTYPE_GREEN)
		{
			pEnemy->DisLife(nDamage, CEnemy::DAMAGETYPE_VIOLET, false);
		}
		if (pEnemy->GetColorType() == CEnemy::COLORTYPE_VIOLET)
		{
			pEnemy->DisLife(nDamage, CEnemy::DAMAGETYPE_GREEN, false);
		}
	}

	// 攻撃の種類に応じてホーミングUIの表示を切り替える
	if ((pEnemy->GetColorType() == CEnemy::COLORTYPE_GREEN)
		&& (pLeftPlayer->GetAttackType() == CLeftPlayer::ATTACKTYPE_VIOLET || pRightPlayer->GetAttackType() == CRightPlayer::ATTACKTYPE_VIOLET))
	{ // 緑の敵が紫を含む三角形に入った場合
		pEnemy->SetHoming(true);
		m_bCollision = true;
	}
	else if ((pEnemy->GetColorType() == CEnemy::COLORTYPE_VIOLET)
		&& (pLeftPlayer->GetAttackType() == CLeftPlayer::ATTACKTYPE_GREEN || pRightPlayer->GetAttackType() == CRightPlayer::ATTACKTYPE_GREEN))
	{
		pEnemy->SetHoming(true);
		m_bCollision = true;
	}
	else
	{
		pEnemy->SetHoming(false);
	}
}

//=============================
// 外積判定
//=============================
bool CTriangle::CrossCollision(D3DXVECTOR3 pos)
{
	D3DXVECTOR3 vecLine = INIT_D3DVEC3;	// 境界線ベクトル
	D3DXVECTOR3 vecToPos = INIT_D3DVEC3;	// 対象物へのベクトル

	// posLeftからposRightに向けての外積判定====================================
	vecLine.x = m_posRight.x - m_posLeft.x;
	vecLine.z = m_posRight.z - m_posLeft.z;
	vecToPos.x = pos.x - m_posLeft.x;
	vecToPos.z = pos.z - m_posLeft.z;
	if (((vecLine.z * vecToPos.x) - (vecLine.x * vecToPos.z) > 0.0f && m_bCrossProduct == true)
		|| ((vecLine.z * vecToPos.x) - (vecLine.x * vecToPos.z) < 0.0f && m_bCrossProduct == false))
	{ // 範囲内
	}
	else
	{ // 範囲外
		return false;
	}

	// posRightからposBaseに向けての外積判定====================================
	vecLine.x = m_posBase.x - m_posRight.x;
	vecLine.z = m_posBase.z - m_posRight.z;
	vecToPos.x = pos.x - m_posRight.x;
	vecToPos.z = pos.z - m_posRight.z;
	if (((vecLine.z * vecToPos.x) - (vecLine.x * vecToPos.z) > 0.0f && m_bCrossProduct == true)
		|| ((vecLine.z * vecToPos.x) - (vecLine.x * vecToPos.z) < 0.0f && m_bCrossProduct == false))
	{ // 範囲内
	}
	else
	{ // 範囲外
		return false;
	}

	// posBaseからposLeftに向けての外積判定=====================================
	vecLine.x = m_posLeft.x - m_posBase.x;
	vecLine.z = m_posLeft.z - m_posBase.z;
	vecToPos.x = pos.x - m_posBase.x;
	vecToPos.z = pos.z - m_posBase.z;
	if (((vecLine.z * vecToPos.x) - (vecLine.x * vecToPos.z) > 0.0f && m_bCrossProduct == true)
		|| (vecLine.z * vecToPos.x) - (vecLine.x * vecToPos.z) < 0.0f && m_bCrossProduct == false)
	{ // 範囲内
		return true;
	}
	else
	{ // 範囲外
		return false;
	}
}

//=============================
// 三角形の面との当たり判定
//=============================
float CTriangle::CollisionSurface(D3DXVECTOR3 pos)
{
	float fHeight = 0.0f;

	// 三角形の面より下にいるのかを判定
	D3DXVECTOR3 vecLine0 = m_posLeft - m_posBase;
	D3DXVECTOR3 vecLine1 = m_posBase - m_posRight;
	D3DXVECTOR3 vecLine2 = m_posRight - m_posLeft;
	D3DXVECTOR3 vecTo0 = pos - m_posBase;
	D3DXVECTOR3 vecTo1 = pos - m_posRight;
	D3DXVECTOR3 vecTo2 = pos - m_posLeft;

	if ((vecLine0.z * vecTo0.x) - (vecLine0.x * vecTo0.z) >= 0.0f
		&& (vecLine1.z * vecTo1.x) - (vecLine1.x * vecTo1.z) >= 0.0f
		&& (vecLine2.z * vecTo1.x) - (vecLine2.x * vecTo1.z) >= 0.0f)
	{ // 対象物がポリゴン上にある
		D3DXVECTOR3 nor;	// 面の法線を格納
		D3DXVECTOR3 vec1 = m_posLeft - m_posBase;
		D3DXVECTOR3 vec2 = m_posRight - m_posBase;
		D3DXVec3Cross(&nor, &vec1, &vec2);
		D3DXVec3Normalize(&nor, &nor);
		
		if (nor.y != 0.0f)
		{ // 法線yが0.0fでない場合[0割り対策]
			fHeight = ((-(pos.x - m_posBase.x) * nor.x - (pos.z - m_posBase.z) * nor.z) / nor.y) + m_posBase.y;
			return fHeight;
		}
	}
	return fHeight;
}

//=============================
// チュートリアル処理
//=============================
void CTriangle::UpdateTutorial(void)
{
	// デバック情報
	CDebugProc* pDebug = CManager::GetDebugProc();

	// シーン情報を取得
	CScene* pScene = CManager::GetScene();
	CTutorial* pTutorial = static_cast<CTutorial*>(pScene);
	if (pTutorial->GetState() == CGame::STATE_CLEAR || pTutorial->GetState() == CGame::STATE_LOSER )
	{ // 終了状態で早期リターン
		return;
	}

	// プレイヤー情報取得
	CLeftPlayer* pLeftPlayer = pTutorial->GetLeftPlayer();		// Lプレイヤー
	CRightPlayer* pRightPlayer = pTutorial->GetRightPlayer();	// Rプレイヤー
	CBasePlayer* pBasePlayer = pTutorial->GetBasePlayer();		// ベースプレイヤー

	// 色指定エラーに対処
	ResetType(pLeftPlayer, pRightPlayer);

	// 位置情報更新
	m_posLeft = pLeftPlayer->GetPosition();		// Lプレイヤー
	m_posRight = pRightPlayer->GetPosition();	// Rプレイヤー
	m_posBase = pBasePlayer->GetPosition();		// ベースプレイヤー

	D3DXCOLOR colLeft = m_colLeft;
	D3DXCOLOR colRight = m_colRight;

	// 色情報更新
	switch (pLeftPlayer->GetAttackType())
	{ // Lplayer
	case CLeftPlayer::ATTACKTYPE_NONE:	// 非攻撃状態
		m_colLeft = COLOR_WHITE;
		break;

	case CLeftPlayer::ATTACKTYPE_GREEN:	// 緑状態
		m_colLeft = COLOR_GREENENEMY;
		break;

	case CLeftPlayer::ATTACKTYPE_VIOLET:	// 紫状態
		m_colLeft = COLOR_VIOLETENEMY;
		break;
	}

	switch (pRightPlayer->GetAttackType())
	{ // Rplayer
	case CRightPlayer::ATTACKTYPE_NONE:	// 非攻撃状態
		m_colRight = COLOR_WHITE;
		break;

	case CRightPlayer::ATTACKTYPE_GREEN:	// 緑状態
		m_colRight = COLOR_GREENENEMY;
		break;

	case CRightPlayer::ATTACKTYPE_VIOLET:	// 紫状態
		m_colRight = COLOR_VIOLETENEMY;
		break;
	}

	if ((m_colLeft.r != colLeft.r && m_colLeft.g != colLeft.g && m_colLeft.b != colLeft.b)
		|| (m_colRight.r != colRight.r && m_colRight.g != colRight.g && m_colRight.b != colRight.b))
	{ // 色が換わっていたら演出追加
		//m_pFrame->SetWallEffect(m_colLeft);
		m_pFrame->SetEdgeEffect(colLeft);
	}

	// 面積の更新
	SetArea();

	// レベル設定
	SetLevel();

	// 他のオブジェクトとの当たり判定
	CollisionOther();

	// 頂点情報の更新
	SetVtx();
}

//=============================
// ゲーム処理
//=============================
void CTriangle::UpdateGame(void)
{
	// デバック情報
	CDebugProc* pDebug = CManager::GetDebugProc();

	// シーン情報を取得
	CScene* pScene = CManager::GetScene();
	CGame* pGame = static_cast<CGame*>(pScene);
	if (pGame->GetState() == CGame::STATE_CLEAR || pGame->GetState() == CGame::STATE_LOSER || pGame->GetEneblePause() == true)
	{ // 終了状態で早期リターン
		return;
	}

	// プレイヤー情報取得
	CLeftPlayer* pLeftPlayer = pGame->GetLeftPlayer();		// Lプレイヤー
	CRightPlayer* pRightPlayer = pGame->GetRightPlayer();	// Rプレイヤー
	CBasePlayer* pBasePlayer = pGame->GetBasePlayer();		// ベースプレイヤー

	// 色指定エラーに対処
	ResetType(pLeftPlayer, pRightPlayer);

	// 位置情報更新
	m_posLeft = pLeftPlayer->GetPosition();		// Lプレイヤー
	m_posRight = pRightPlayer->GetPosition();	// Rプレイヤー
	m_posBase = pBasePlayer->GetPosition();		// ベースプレイヤー

	D3DXCOLOR colLeft = m_colLeft;
	D3DXCOLOR colRight = m_colRight;

	// 色情報更新
	switch (pLeftPlayer->GetAttackType())
	{ // Lplayer
	case CLeftPlayer::ATTACKTYPE_NONE:	// 非攻撃状態
		m_colLeft = COLOR_WHITE;
		break;

	case CLeftPlayer::ATTACKTYPE_GREEN:	// 緑状態
		m_colLeft = COLOR_GREENENEMY;
		break;

	case CLeftPlayer::ATTACKTYPE_VIOLET:	// 紫状態
		m_colLeft = COLOR_VIOLETENEMY;
		break;
	}

	switch (pRightPlayer->GetAttackType())
	{ // Rplayer
	case CRightPlayer::ATTACKTYPE_NONE:	// 非攻撃状態
		m_colRight = COLOR_WHITE;
		break;

	case CRightPlayer::ATTACKTYPE_GREEN:	// 緑状態
		m_colRight = COLOR_GREENENEMY;
		break;

	case CRightPlayer::ATTACKTYPE_VIOLET:	// 紫状態
		m_colRight = COLOR_VIOLETENEMY;
		break;
	}

	if ((m_colLeft.r != colLeft.r && m_colLeft.g != colLeft.g && m_colLeft.b != colLeft.b)
		|| (m_colRight.r != colRight.r && m_colRight.g != colRight.g && m_colRight.b != colRight.b))
	{ // 色が換わっていたら演出追加
		//m_pFrame->SetWallEffect(m_colLeft);
		m_pFrame->SetEdgeEffect(colLeft);
	}

	// 面積の更新
	SetArea();

	// レベル設定
	SetLevel();

	// 他のオブジェクトとの当たり判定
	CollisionOther();

	// 頂点情報の更新
	SetVtx();
}

//=============================
// 頂点座標の更新
//=============================
void CTriangle::SetVtx(void)
{
	// アルファ値変更
	m_colLeft.a = m_fAlpha;
	m_colRight.a = m_fAlpha;
	m_colBase.a = m_fAlpha;

	// 高度変更
	m_posLeft.y += CHANGE_Y;
	m_posRight.y += CHANGE_Y;

	VERTEX_3D* pVtx;
	// 頂点バッファをロックし、頂点情報へのポインタを取得
	m_pVtxBuff->Lock(0, 0, (void**)&pVtx, 0);

	// 頂点座標の設定
	pVtx[0].pos = m_posLeft;
	pVtx[1].pos = m_posRight;
	pVtx[2].pos = m_posBase;

	// rhwの設定
	pVtx[0].nor = NORMAL;
	pVtx[1].nor = NORMAL;
	pVtx[2].nor = NORMAL;

	// 頂点カラーの設定
	pVtx[0].col = m_colLeft;
	pVtx[1].col = m_colRight;
	pVtx[2].col = m_colBase;

	// テクスチャ座標の設定
	pVtx[0].tex = D3DXVECTOR2(0.0f, 0.0f);
	pVtx[1].tex = D3DXVECTOR2(1.0f, 0.0f);
	pVtx[2].tex = D3DXVECTOR2(0.0f, 1.0f);

	// 頂点バッファをアンロック
	m_pVtxBuff->Unlock();
}

//=============================
// 頂点色の更新
//=============================
void CTriangle::SetColor(void)
{
	// アルファ値変更
	m_colLeft.a = m_fAlpha;
	m_colRight.a = m_fAlpha;
	m_colBase.a = m_fAlpha;

	VERTEX_3D* pVtx;
	// 頂点バッファをロックし、頂点情報へのポインタを取得
	m_pVtxBuff->Lock(0, 0, (void**)&pVtx, 0);

	// 頂点カラーの設定
	pVtx[0].col = m_colLeft;
	pVtx[1].col = m_colRight;
	pVtx[2].col = m_colBase;

	// 頂点バッファをアンロック
	m_pVtxBuff->Unlock();
}

//=============================
// 面積の更新
//=============================
void CTriangle::SetArea(void)
{
	float fSquare = (m_posLeft.x - m_posBase.x) * (m_posRight.z - m_posBase.z) - (m_posRight.x - m_posBase.x) * (m_posLeft.z - m_posBase.z);
	fSquare = std::abs(fSquare);	// 絶対値に変換
	m_fArea = fSquare * 0.005f;	// 面積を実数より小さくなるよう変換
}

//=============================
// 双方の色が異なる場合の対処
//=============================
void CTriangle::ResetType(CLeftPlayer* pLaftPlayer, CRightPlayer* pRightPlayer)
{
	if (pLaftPlayer->GetAttackType() == pRightPlayer->GetAttackType())
	{
		return;
	}
	else
	{
		switch (pLaftPlayer->GetAttackType())
		{
		case CLeftPlayer::ATTACKTYPE_GREEN:	// 緑
			pRightPlayer->SetAttackType(CRightPlayer::ATTACKTYPE_GREEN);
			break;

		case CLeftPlayer::ATTACKTYPE_VIOLET:	// 紫
			pRightPlayer->SetAttackType(CRightPlayer::ATTACKTYPE_VIOLET);
			break;
		}
	}
}