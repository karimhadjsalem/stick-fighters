#include <afxwin.h>
#include <afxext.h>
#include <vector>
using namespace std;

class CMainFrame : public CFrameWnd
{
	public:
		CMainFrame();
		CPoint m_StartPoint, m_EndPoint;
		CToolBar m_ToolBar;
		CPen PenNormal, PenSelected;
		
		int m_UnitSize, m_stdUnitSize, m_hscroll, m_vscroll,m_xmax,m_ymax;
		enum ToolNames{TB_SELECT, TB_LINE, TB_BOX, TB_CIRCLE, TB_PLAYER, TB_TRIGGER};
		ToolNames m_Tool;
		struct DrawObject{
			int type, weight;
			bool player_ground;
			double x1, x2, y1, y2;
		};
		struct PlayerObject{
			bool Human;
			double x, y;
			int body_type;
			int ai_level;
		};
		int selected;
		bool DrawnSelected, MapType;
		bool player_ground, back_ground, draw_player_ground;
		bool temp_player_human;
		int temp_player_type, temp_player_ai_level;
		vector<DrawObject> Drawn;
		vector<DrawObject> RedoDrawn;
		vector<PlayerObject> RedoPlayers;
		vector<int> Redo;
		vector<int> Undo;
		vector<PlayerObject> Players;
	protected:
		DECLARE_DYNCREATE(CMainFrame)

		int OnCreate(LPCREATESTRUCT lpCreateStruct);
		void OnFileOpen();
		void OnFileSave();
		void OnFileNew();
		void OnEditUndo();
		void OnEditRedo();
		void OnEditClearAll();
		void OnViewPlayerGround();
		void OnViewBackGround();
		void OnLayerPlayerGround();
		void OnLayerBackGround();
		void OnUpdateViewPlayerGround(CCmdUI* pCmdUI);
		void OnUpdateViewBackGround(CCmdUI* pCmdUI);
		void OnUpdateLayerPlayerGround(CCmdUI* pCmdUI);
		void OnUpdateLayerBackGround(CCmdUI* pCmdUI);
		void OnPaint();
		void ReDraw();
		void OnDestroy();
		void OnTBButtonSelect();
		void OnTBButtonLine();
		void OnTBButtonBox();
		void OnTBButtonCircle();
		void OnTBButtonPlayer();
		void OnTBButtonZoomIn();
		void OnTBButtonZoomOut();
		void OnTBButtonTrigger();
		void OnLButtonDown(UINT nFlags, CPoint point);
		void OnLButtonUp(UINT nFlags, CPoint point);
		void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
		void OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
		void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
		void BigPix(int x,int y);
		void ClearMe();
		void TempDraw(UINT nFlags, CPoint point);
		void OnMouseMove(UINT nFlags, CPoint point);
		void OnSize(UINT nType, int cx, int cy);		
		CPoint FindFloor(CPoint point);
		void DrawPlayerBox(CPoint point, int p);
		void DrawTrigger(CPoint Start, CPoint End, int p);
		

		/*
		void OnShowWindow(BOOL bShow, UINT nStatus);
		void OnActivate(UINT nState, CWnd *pWndOther, BOOL bMinimized);
		void OnPaint();
		void OnSize(UINT nType, int cx, int cy);
		void OnMove(int x, int y);
		void OnDestroy();
		void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
		void OnLButtonDown(UINT nFlags, CPoint point);
		void OnRButtonUp(UINT nFlags, CPoint point);
		void OnLButtonDblClk(UINT nFlags, CPoint point);
		*/
		DECLARE_MESSAGE_MAP()
};

class CMapEditorApp : public CWinApp
{
	virtual BOOL InitInstance(){
		m_pMainWnd = new CMainFrame;
		m_pMainWnd->ShowWindow(SW_SHOW);
		m_pMainWnd->UpdateWindow();
		return true;
	}
};