//========================================================
// 
// チュートリアルUI処理[tutorialUI.h]
// Author : Kajino Hiyori _Create2026/08/04
//
//========================================================
#ifndef _TUTORIAL_UI_H_
#define _TUTORIAL_UI_H_
//=============================
// インクルードファイル
//=============================
#include "main.h"
#include "object.h"
#include "player_protocol.h"
#include "induction.h"

//=============================
// 前方宣言
//=============================
class CPolygon3D;		// ポリゴン3Dクラス
class CPolygon2D;		// ポリゴン2Dクラス
class CBillboardAnim;	// ビルボードアニメーションクラス
class CInduction;		// 誘導クラス
class CRunning;			// 敵クラス
class CModeSelectUI;	// モード選択クラス
class CMoveUI;			// 移動UIクラス
class CAttackUI;		// 攻撃UIクラス

//=============================
// チュートリアルUIクラス
//=============================
class CTutorialUI : public CObject
{
public:
	// フェーズ
	typedef enum
	{
		PHASE_START = 0,	// 開始
		PHASE_MOVE,			// 移動
		PHASE_COLORCHANGE,	// 色変更
		PHASE_COLORINFO,	// 色説明	
		PHASE_ATTACK,		// 攻撃
		PHASE_DAMAGE,		// 被弾
		PHASE_MODESELECT,	// モード選択
		PHASE_MAX
	}PHASE;

	// 吹き出しの種類
	typedef enum
	{
		BALLOON_NONE = -1,
		BALLOON_000,	// チュートリアル起動
		BALLOON_001,	// プログラムを開始します
		BALLOON_002,	// 中央のUFOの体力が0になったら
		BALLOON_003,	// ゲームオーバーです!!
		BALLOON_004,	// 下のゲージの減り具合に
		BALLOON_005,	// 注意してください!!
		BALLOON_006,	// それでは始めましょう!
		BALLOON_007,	// それでは始めましょう!
		BALLOON_008,	// 水色のエリアに向かいましょう
		BALLOON_009,	// オレンジのエリアに向かいましょう
		BALLOON_010,	// 黄色のエリアに向かいましょう
		BALLOON_011,	// 黄色のエリアに向かいましょう
		BALLOON_012,	// UFOも黄色のエリアに連れていきましょう
		BALLOON_013,	// UFOも黄色のエリアに連れていきましょう
		BALLOON_014,	// オレンジのロボにぶつかってみましょう
		BALLOON_015,	// 水色のロボにぶつかってみましょう
		BALLOON_016,	// 色を切り換えます
		BALLOON_017,	// 色を切り換えます
		BALLOON_018,	// 互いにぶつかることで
		BALLOON_019,	// 色を換えることができます!
		BALLOON_020,	// 他にもこんな方法で
		BALLOON_021,	// 色を換えることができます!
		BALLOON_022,	// 次は敵の倒し方です
		BALLOON_023,	// 矢印の方向へ行きましょう!
		BALLOON_024,	// 2体の敵を三角形で囲みましょう
		BALLOON_025,	// 2体の敵を三角形で囲みましょう
		BALLOON_026,	// 攻撃しましょう!
		BALLOON_027,	// 攻撃しましょう!
		BALLOON_028_01,	// 三角形の色と違う色の敵に[緑で攻撃]
		BALLOON_028_02,	// 三角形の色と違う色の敵に[紫で攻撃]
		BALLOON_029,	// 大ダメージを与えました!
		BALLOON_030,	// このように色を換えながら
		BALLOON_031,	// 敵を倒しましょう!
		BALLOON_032,	// 最後にもう一度!!!!
		BALLOON_033,	// 最後にもう一度!!!!
		BALLOON_034,	// 以上でプログラムを終了します
		BALLOON_035,	// お疲れ様でした!
		BALLOON_036,	// ゲームを始める場合は青い矢印の方向へ!
		BALLOON_037,	// タイトルに戻る場合はオレンジの矢印の方向へ!
		BALLOON_OK_L,	// OK!!
		BALLOON_OK_R,	// OK!!
		BALLOON_MAX
	}BALLOON;

	// 操作方法のステート管理
	typedef enum
	{
		STATE_STOP = 0,	// 停止
		STATE_MOVE,		// 移動
		STATE_ALL,		// 全操作開放
		STATE_MAX
	}STATE;

	// 吹き出し以外のテクスチャ種類
	typedef enum
	{
		TYPE_NONE = -1,	// 初期化
		TYPE_ARROW_L,	// L用の矢印
		TYPE_ARROW_R,	// R用の矢印
		TYPE_RETURN,	// タイトルに戻る案内
		TYPE_ANIM_L,	// Lが持つアニメーション
		TYPE_ANIM_R,	// Rが持つアニメーション
		TYPE_MAX
	}TYPE;

	// 吹き出しの状態
	typedef enum
	{
		BALLOONSTATE_NONE = 0,	// 通常
		BALLOONSTATE_EXPANSION,	// 拡大
		BALLOONSTATE_REDUCATION,	// 縮小
		BALLOONSTATE_NOTDISP,		// 非表示
		BALLOONSTATE_MAX
	}BALLOONSTATE;

	CTutorialUI(CObject::PRIORITY priority = CObject::PRIORITY_UI);
	~CTutorialUI();
	static CTutorialUI* Create(void);
	HRESULT Init(void);
	void Uninit(void);
	void Update(void);
	void Draw(void);
	void SetPosition(D3DXVECTOR3 pos) {}
	void SetBalloon(BALLOON balloon, int nIdx);
	void AddChangeCounter(int nAdd) { m_nChangeCounter += nAdd; }
	PHASE GetPhase(void) { return m_phase; }
	STATE GetState(void) { return m_state; }
	void ResetBalloon(int nIdx) { m_abEnableSet[nIdx] = true; }

private:
	void UpdateStart(void);
	void UpdateMove(void);
	void UpdateColorChange(void);
	void UpdateColotInfo(void);
	void UpdateAttack(void);
	void UpdateDamage(void);

	void UpdateModeSelect(void);
	void ResetBalloon(void) { m_abEnableSet[0] = true; m_abEnableSet[1] = true; }
	void UpdateBalloon(void);
	void SetArrow(D3DXVECTOR3 cyanDest, D3DXVECTOR3 orangeDest);
	void UpdateArrow(D3DXVECTOR3 cyanDest, D3DXVECTOR3 orangeDest);
	void DestroyArrow(void);
	void DestroyArrow(int nIdx);
	void UpdateTitleInfo(void);
	void EnemyGenerater(void);
	void DestroyEnemy(void);
	D3DXVECTOR3 m_aPosPlayers[NUM_PLAYABLEPLAYER];	// プレイヤーの位置情報
	CInduction* m_apInduction[NUM_PLAYABLEPLAYER];	// 誘導エリアの用意
	CPolygon3D* m_apArrow[NUM_PLAYABLEPLAYER];	// 矢印情報
	D3DXVECTOR3 m_rotArrow[NUM_PLAYABLEPLAYER];	// 矢印方向情報
	CPolygon3D* m_apBalloon[NUM_PLAYABLEPLAYER];	// 吹き出し情報
	D3DXMATRIX m_mtxBalloon[NUM_PLAYABLEPLAYER];	// 吹き出しのマトリックス情報
	int m_aSetCounter[NUM_PLAYABLEPLAYER];			// セット状態を管理
	BALLOON m_aBalloonNext[NUM_PLAYABLEPLAYER];		// 次に表示する吹き出しを管理
	BALLOONSTATE m_aBalloonState[NUM_PLAYABLEPLAYER];				// 吹き出しの状態
	CBillboardAnim* m_apAnime[NUM_PLAYABLEPLAYER];		// アニメーション情報
	CRunning* m_pGreenEnemy;	// 緑敵
	CRunning* m_pVioletEnemy;	// 紫敵
	CModeSelectUI* m_pStartGame;	// ゲーム判定
	CModeSelectUI* m_pReturnTitle;	// タイトル判定
	CMoveUI* m_pLeftMove;			// 移動表示[Lplayer]
	CMoveUI* m_pRightMove;			// 移動表示[Rplayer]
	CAttackUI* m_pLeftAttack;		// 攻撃表示[Lplayer]
	CAttackUI* m_pRightAttack;		// 攻撃表示[Rplayer]
	CPolygon2D* m_pTitleInfo;		// タイトルに戻る案内
	bool m_bAlpha;			// 案内の透明度管理
	PHASE m_phase;			// 現在の状況
	STATE m_state;		// 操作状態を管理
	int m_nPhaseCounter;	// フェーズ遷移管理
	bool m_bSort;			// UIの表示位置に応じて描画順を入れ替え[false : Lが奥 / true : Rが奥]
	bool m_abEnableSet[NUM_PLAYABLEPLAYER];	// 吹き出しの設定管理[false : 設定不可 / true : 設定可能]
	bool m_abSetOK[NUM_PLAYABLEPLAYER];		// 遷移管理[LR個々で判定を取る場合]
	int m_nChangeCounter;	// 次のフェーズに必要な回数管理
	CInduction::AREA_IN m_areaInOld;	// 過去の状態を格納
	static const char* m_apSpeechBalloon[BALLOON_MAX];	// 吹き出しテクスチャ名
	static const char* m_apFileName[TYPE_MAX];	// テクスチャ名
};
#endif // !_GAME_UI_H_