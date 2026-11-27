//========================================================
// 
// アイテム処理[rightplayer.cpp]
// Author : Kajino Hiyori _Create2026/06/02
//
//========================================================
//=============================
// インクルードファイル
//=============================
#include "main.h"
#include "obsculate.h"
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

//=============================
// マクロ定義
//=============================
#define CORRECTION_MOVE		(0.1f)	// 移動の減衰係数
#define JUMP				(5.0f)	// ジャンプ高度
#define PARTICLE_LIFE		(20)	// パーティクル寿命
#define EXPLOSION_DAMAGE	(360)	// 爆発によるダメージ

//=============================
// 静的メンバ変数宣言
//=============================
const char* CObsculate::m_apFileName[] =
{
	"data\\MODEL\\obsculate\\00_fence.x",	// 柵[0]
	"data\\MODEL\\obsculate\\01_drumcan.x",	// ドラム缶[1]
};
int CObsculate::m_nNumAll = 0;

//=============================
// コンストラクタ
//=============================
CObsculate::CObsculate(CObject::PRIORITY priority) : CObjectX(priority)
{
	// 値のクリア
	m_type = TYPE_NONE;	// 種類
	m_move = INIT_D3DVEC3;	// 移動量
	m_fLength = 0.0f;	// 対角線の長さ
	m_fAngle = 0.0f;	// 対角線の角度
	m_fWidth = 0.0f;	// 横幅
	m_fDepth = 0.0f;	// 奥行き
	m_bJump = false;	// ジャンプ
	m_nNumAll++;
}

//=============================
// デストラクタ
//=============================
CObsculate::~CObsculate()
{

}

//=============================
// アイテム生成処理
//=============================
CObsculate* CObsculate::Create(D3DXVECTOR3 pos, D3DXVECTOR3 rot, TYPE type)
{
	CObsculate* pObsculate = NULL;	// オブジェクトへのポインタを用意
	if (pObsculate == NULL)
	{ // NULLが設定できている場合
		pObsculate = new CObsculate;
		if (pObsculate != NULL)
		{ // インスタンス生成に成功した場合
			// 初期化処理
			pObsculate->Init(pos, rot, type);

			return pObsculate;
		}
	}
	// インスタンス生成に失敗
	return NULL;
}

//=============================
// 初期化処理
//=============================
HRESULT CObsculate::Init(D3DXVECTOR3 pos, D3DXVECTOR3 rot, TYPE type)
{
	// モデルを用意
	CObjectX::Init(pos, rot, m_apFileName[type]);
	m_type = type;
	// 種類設定
	SetType(TYPE_OBSCURATE);
	D3DXVECTOR3 vtxMin = CObjectX::GetVtxMin();	// 最小値
	D3DXVECTOR3 vtxMax = CObjectX::GetVtxMax();	// 最大値
	m_fWidth = vtxMax.x - vtxMin.x;	// 横幅
	m_fDepth = vtxMax.z - vtxMin.z;	// 奥行き

	m_fLength = sqrtf(m_fWidth * m_fWidth + m_fDepth * m_fDepth) * 0.5f;	// 対角線の長さ
	m_fAngle = atan2f(m_fWidth, m_fDepth);				// 対角線の長さ
	return S_OK;
}

//=============================
// 終了処理
//=============================
void CObsculate::Uninit(void)
{
	// オブジェクト破棄
	CObjectX::Uninit();
	m_nNumAll--;
}

//=============================
// 更新処理
//=============================
void CObsculate::Update(void)
{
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

		break;

	case CScene::MODE_RANKING:	// ランキング
		break;

	case CScene::MODE_CREDIT:	// クレジット
		break;
	}
}

//=============================
// 描画処理
//=============================
void CObsculate::Draw(void)
{
	// アイテムの描画
	CObjectX::Draw();
}

//=============================
// 他のオブジェクトとの当たり判定
//=============================
bool CObsculate::CollisionOther(D3DXVECTOR3* pPos, D3DXVECTOR3 posOld, float fRadius, float fHeight)
{
	CDebugProc* pDebug = CManager::GetDebugProc();
	D3DXVECTOR3 posLocal = *pPos;

	bool bCollision = false;	// 衝突判定

	// オブジェクト情報の獲得
	D3DXVECTOR3 posObj = CObjectX::GetPosition();	// 位置
	D3DXVECTOR3 rotObj = CObjectX::GetRotation();	// 向き
	D3DXVECTOR3 vtxMin = CObjectX::GetVtxMin();		// 最小値
	D3DXVECTOR3 vtxMax = CObjectX::GetVtxMax();		// 最大値

	// 各頂点の座標計算
	D3DXVECTOR3 posLeftBack = INIT_D3DVEC3;	// モデル左奥の座標
	posLeftBack.x = posObj.x - sinf(-rotObj.y + m_fAngle) * m_fLength;
	posLeftBack.y = 0.0f;
	posLeftBack.z = posObj.z + cosf(-rotObj.y + m_fAngle) * m_fLength;
	D3DXVECTOR3 posRightBack = INIT_D3DVEC3;	// モデル右奥の座標
	posRightBack.x = posObj.x + sinf(rotObj.y + m_fAngle) * m_fLength;
	posRightBack.y = 0.0f;
	posRightBack.z = posObj.z + cosf(rotObj.y + m_fAngle) * m_fLength;
	D3DXVECTOR3 posLeftFront = INIT_D3DVEC3;	// モデル左手前の座標
	posLeftFront.x = posObj.x - sinf(rotObj.y + m_fAngle) * m_fLength;
	posLeftFront.y = 0.0f;
	posLeftFront.z = posObj.z - cosf(rotObj.y + m_fAngle) * m_fLength;
	D3DXVECTOR3 posRightFront = INIT_D3DVEC3;	// モデル右手前の座標
	posRightFront.x = posObj.x + sinf(-rotObj.y + m_fAngle) * m_fLength;
	posRightFront.y = 0.0f;
	posRightFront.z = posObj.z - cosf(-rotObj.y + m_fAngle) * m_fLength;

	D3DXVECTOR3 vecLineLBRB = posRightBack - posLeftBack;	// 左奥→右奥
	D3DXVECTOR3 vecLineRBRF = posRightFront - posRightBack;	// 右奥→右手前
	D3DXVECTOR3 vecLineRFLF = posLeftFront - posRightFront;	// 右手前→左手前
	D3DXVECTOR3 vecLineLFLB = posLeftBack - posLeftFront;	// 左手前→左奥

	D3DXVECTOR3 vecMove = posLocal - posOld;	// 移動ベクトル
	D3DXVECTOR3 vecToPos = INIT_D3DVEC3;	// 対象ベクトル
	float fRate = 0.0f;	// 全体比率
	float fAllArea = 0.0f;	// 全体面積
	float fRateArea = 0.0f;	// 比率面積

	// オブジェクトとの当たり判定[Y] 
	if (posLocal.y > vtxMax.y + posObj.y || posLocal.y + fHeight < vtxMin.y + posObj.y)
	{
		return bCollision;
	}

	// オブジェクトとの当たり判定[XZ]
	switch (m_type)
	{ // オブジェクトごとに判定切り替え
	case TYPE_FENCE:	// フェンス
		if ((CrossCollisionLeft(posLocal, posLeftBack, vecLineLBRB) == true)		// 左奥基準
			&& (CrossCollisionLeft(posLocal, posRightFront, vecLineRFLF) == true)	// 右手前基準
			&& (CrossCollisionLeft(posLocal, posLeftFront, vecLineLFLB) == true)	// 左手前基準
			&& (CrossCollisionLeft(posLocal, posRightBack, vecLineRBRF) == true))	// 右奥基準
		{ // オブジェクトにめり込んでいる
			// どこから侵入したかの判定
			if (CrossCollisionLeft(posOld, posLeftBack, vecLineLBRB) == false)
			{ // 左奥から侵入
				vecToPos = posLocal - posLeftBack;	// 対象ベクトル
				fAllArea = (vecLineLBRB.z * vecMove.x) - (vecLineLBRB.x * vecMove.z);	// 全体面積
				fRateArea = (vecToPos.z * vecMove.x) - (vecToPos.x * vecMove.z);	// 比率面積
				fRate = fRateArea / fAllArea;	// 比率を求める
			}
			else if (CrossCollisionLeft(posOld, posRightBack, vecLineRBRF) == false)
			{ // 右奥から侵入
				vecToPos = posLocal - posRightBack;	// 対象ベクトル
				fAllArea = (vecLineRBRF.z * vecMove.x) - (vecLineRBRF.x * vecMove.z);	// 全体面積
				fRateArea = (vecToPos.z * vecMove.x) - (vecToPos.x * vecMove.z);	// 比率面積
				fRate = fRateArea / fAllArea;	// 比率を求める
			}
			else if (CrossCollisionLeft(posOld, posRightFront, vecLineRFLF) == false)
			{ // 右手前から侵入
				vecToPos = posLocal - posRightFront;	// 対象ベクトル
				fAllArea = (vecLineRFLF.z * vecMove.x) - (vecLineRFLF.x * vecMove.z);	// 全体面積
				fRateArea = (vecToPos.z * vecMove.x) - (vecToPos.x * vecMove.z);	// 比率面積
				fRate = fRateArea / fAllArea;	// 比率を求める
			}
			else if (CrossCollisionLeft(posOld, posLeftFront, vecLineLFLB) == false)
			{ // 左手前から侵入
				vecToPos = posLocal - posLeftFront;	// 対象ベクトル
				fAllArea = (vecLineLFLB.z * vecMove.x) - (vecLineLFLB.x * vecMove.z);	// 全体面積
				fRateArea = (vecToPos.z * vecMove.x) - (vecToPos.x * vecMove.z);	// 比率面積
				fRate = fRateArea / fAllArea;	// 比率を求める
			}
			bCollision = true;
			*pPos = posOld;
		}
		break;

	case TYPE_DRUMCAN:	// ドラム缶
		// 距離を設定
		float fDistance = ((posLocal.x - posObj.x) * (posLocal.x - posObj.x)) + ((posLocal.z - posObj.z) * (posLocal.z - posObj.z));
		fDistance = sqrtf(fDistance);
		float fCollisionSize = vtxMax.x + fRadius;
		if (fDistance <= fCollisionSize)
		{ // めり込んだ場合
			float fMove = atan2f(posLocal.x - posObj.x, posLocal.z - posObj.z);	// 角度設定
			fMove = AngleNormalize(fMove);
			posLocal.x = fCollisionSize * sinf(fMove) + posObj.x;	// 円周上に補正
			posLocal.z = fCollisionSize * cosf(fMove) + posObj.z;	// 円周上に補正 

			// 2点間の距離を再設定
			bCollision = true;
			bCollision = true;
			*pPos = posLocal;
		}
		break;
	}

	return bCollision;

}

//=============================
// ジャンプ処理
//=============================
void CObsculate::SetJump(void)
{
	if (m_bJump == false)
	{
		m_move.y = JUMP;
		m_bJump = true;
	}
}

//=============================
// 爆発処理
//=============================
void CObsculate::Explosion(float fRadius)
{
	if (m_type != TYPE_DRUMCAN)
	{ // ドラム缶でない場合は早期リターン
		return;
	}

	D3DXVECTOR3 pos = CObjectX::GetPosition();

	// 規定範囲以内の敵を爆破
	for (int nCntPriority = 0; nCntPriority < MAX_PRIORITY; nCntPriority++)
	{
		CObject* pObject = CObject::GetTop(nCntPriority);	// 先頭アドレスを取得
		while (pObject != NULL)
		{ // 次のオブジェクトがある限りループ
			CObject* pObjectNext = pObject->GetNext();	// 次のオブジェクトへのポインタを設定

			//if (pObject->GetType() == CObject::TYPE_ENEMY)
			//{ // 敵の場合
			//	CEnemy* pEnemy = static_cast<CEnemy*>(pObject);	// 敵型にキャスト
			//	float fDistance = ((pEnemy->GetPosition().x - pos.x) * (pEnemy->GetPosition().x - pos.x)) + ((pEnemy->GetPosition().z - pos.z) * (pEnemy->GetPosition().z - pos.z));
			//	fDistance = sqrtf(fDistance);	// 敵と自身の距離を測定
			//
			//	if (fDistance < fRadius)
			//	{ // 規定範囲内に敵がいる場合大ダメージ
			//		pEnemy->DisLife(EXPLOSION_DAMAGE, CEnemy::DAMAGETYPE_BOMB);
			//	}
			//}

			pObject = pObjectNext;	// NULL判定を行う
		}
	}

	// 自身の破棄
	Release();

	// パーティクル設定
	CParticle::Create(pos, CParticle::TYPE_EXPLOSION, COLOR_ORANGE, PARTICLE_LIFE);
}

//=============================
// 外部ファイル書き出し
//=============================
void CObsculate::Save(void)
{
	FILE* pFile = fopen("data\\SCRIPTS\\stage.txt", "w");
	int nNum = 0;
	
	for (int nCntPriority = 0; nCntPriority < MAX_PRIORITY; nCntPriority++)
	{
		CObject* pObject = CObject::GetTop(nCntPriority);	// 先頭アドレスを取得
		while (pObject != NULL)
		{ // 次のオブジェクトがある限りループ
			CObject* pObjectNext = pObject->GetNext();	// 次のオブジェクトへのポインタを設定
	
			if (pObject->GetType() == CObject::TYPE_OBSCURATE)
			{
				nNum++;
			}
	
			pObject = pObjectNext;	// NULL判定を行う
		}
	}
	
	if (pFile != NULL)
	{
		fprintf(pFile, "%d ", nNum);	// 総数
	
		for (int nCntPriority = 0; nCntPriority < MAX_PRIORITY; nCntPriority++)
		{
			CObject* pObject = CObject::GetTop(nCntPriority);	// 先頭アドレスを取得
			while (pObject != NULL)
			{ // 次のオブジェクトがある限りループ
				CObject* pObjectNext = pObject->GetNext();	// 次のオブジェクトへのポインタを設定
	
				if (pObject->GetType() == CObject::TYPE_OBSCURATE)
				{
					CObsculate* pObsculate = static_cast<CObsculate*>(pObject);
					int nType = static_cast<int>(pObsculate->GetType());
					float fHeight = pObsculate->GetPosition().y + 100.0f;
					fprintf(pFile, "%d %f %f %f %f %f %f ", 
						nType, 
						pObsculate->GetPosition().x, fHeight, pObsculate->GetPosition().z,
						pObsculate->GetRotation().x, pObsculate->GetRotation().y, pObsculate->GetRotation().z);
				}
	
				pObject = pObjectNext;	// NULL判定を行う
			}
		}
	
		fclose(pFile);
	}
}

//=============================
// 外部ファイル読み込み
//=============================
void CObsculate::Load(void)
{
	FILE* pFile = fopen("data\\SCRIPTS\\stage.txt", "r");
	int nNum = 0;
	
	if (pFile != NULL)
	{
		// 外部ファイルから読み込む
		fscanf(pFile, "%d", &nNum);
		for (int nCntObj = 0; nCntObj < nNum; nCntObj++)
		{
			TYPE type;
			D3DXVECTOR3 pos = INIT_D3DVEC3;
			D3DXVECTOR3 rot = INIT_D3DVEC3;
			
			fscanf(pFile, "%d", &type);
			fscanf(pFile, "%f", &pos.x);
			fscanf(pFile, "%f", &pos.y);
			fscanf(pFile, "%f", &pos.z);
			fscanf(pFile, "%f", &rot.x);
			fscanf(pFile, "%f", &rot.y);
			fscanf(pFile, "%f", &rot.z);
			
			CObsculate::Create(pos, rot, type);
		}
		fclose(pFile);
	}
}

//=============================
// チュートリアル処理
//=============================
void CObsculate::UpdateTutorial(void)
{
	// オブジェクトの情報を取得	
	D3DXVECTOR3 pos = CObjectX::GetPosition();	// 現在地の取得
	D3DXVECTOR3 rot = CObjectX::GetRotation();

	// シーン情報を取得
	CScene* pScene = CManager::GetScene();
	CTutorial* pTutorial = static_cast<CTutorial*>(pScene);

	// デバッグ情報を取得
	CDebugProc* pDebug = CManager::GetDebugProc();

	// オブジェクト3Dとの当たり判定
	CMeshField* pMeshField = pTutorial->GetMeshField();
	float fHeight = pMeshField->GetHeight(pos);
	if (m_bJump == false || fHeight >= pos.y)
	{
		pos.y = fHeight;
		m_bJump = false;
	}

	// 重力
	m_move.y -= GRAVITY;

	// 位置更新
	pos += m_move;

	// 移動量の更新
	m_move.x += (0.0f - m_move.x) * CORRECTION_MOVE;
	m_move.y += (0.0f - m_move.y) * CORRECTION_MOVE;
	m_move.z += (0.0f - m_move.z) * CORRECTION_MOVE;

	SetPosition(pos);
	SetRotation(rot);
}

//=============================
// ゲーム処理
//=============================
void CObsculate::UpdateGame(void)
{
	// オブジェクトの情報を取得	
	D3DXVECTOR3 pos = CObjectX::GetPosition();	// 現在地の取得
	D3DXVECTOR3 rot = CObjectX::GetRotation();

	// シーン情報を取得
	CScene* pScene = CManager::GetScene();
	CGame* pGame = static_cast<CGame*>(pScene);

	if (pGame->GetEneblePause() == true)
	{ // ポーズ中は早期リターン
		return;
	}

	// デバッグ情報を取得
	CDebugProc* pDebug = CManager::GetDebugProc();

	// オブジェクト3Dとの当たり判定
	CMeshField* pMeshField = pGame->GetMeshField();
	float fHeight = pMeshField->GetHeight(pos);
	if (m_bJump == false || fHeight >= pos.y)
	{
		pos.y = fHeight;
		m_bJump = false;
	}

	// 重力
	m_move.y -= GRAVITY;

	// 位置更新
	pos += m_move;

	// 移動量の更新
	m_move.x += (0.0f - m_move.x) * CORRECTION_MOVE;
	m_move.y += (0.0f - m_move.y) * CORRECTION_MOVE;
	m_move.z += (0.0f - m_move.z) * CORRECTION_MOVE;

	SetPosition(pos);
	SetRotation(rot);
}