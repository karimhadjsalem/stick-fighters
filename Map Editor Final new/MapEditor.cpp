#include <stdio.h>
#include <math.h>
#include "MapEditor.h"
#include <iostream>
#include <fstream>
#include <string>
#include "resource.h"
#include "MyDialog.h"
#include "MyDialog11.h"

using namespace std;

IMPLEMENT_DYNCREATE(CMainFrame, CFrameWnd)
BEGIN_MESSAGE_MAP(CMainFrame, CFrameWnd)
	ON_WM_CREATE()
	ON_COMMAND(IDR_FILE_OPEN, OnFileOpen)
	ON_COMMAND(IDR_FILE_SAVE, OnFileSave)
	ON_COMMAND(IDR_FILE_NEW, OnFileNew)
	ON_COMMAND(IDR_EDIT_UNDO, OnEditUndo)
	ON_COMMAND(IDR_EDIT_REDO, OnEditRedo)
	ON_COMMAND(IDR_EDIT_CLEAR_ALL, OnEditClearAll)
	ON_COMMAND(IDR_VIEW_PLAYERGROUND, OnViewPlayerGround)
	ON_COMMAND(IDR_VIEW_BACKGROUND, OnViewBackGround)
	ON_COMMAND(IDR_LAYER_BACKGROUND, OnLayerBackGround)
	ON_COMMAND(IDR_LAYER_PLAYERGROUND, OnLayerPlayerGround)
	ON_UPDATE_COMMAND_UI(IDR_VIEW_PLAYERGROUND, OnUpdateViewPlayerGround)
	ON_UPDATE_COMMAND_UI(IDR_VIEW_BACKGROUND, OnUpdateViewBackGround)
	ON_UPDATE_COMMAND_UI(IDR_LAYER_PLAYERGROUND, OnUpdateLayerPlayerGround)
	ON_UPDATE_COMMAND_UI(IDR_LAYER_BACKGROUND, OnUpdateLayerBackGround)
	ON_WM_PAINT()
	ON_WM_DESTROY()
	ON_COMMAND(IDR_BUTTON_SELECT,	OnTBButtonSelect)
	ON_COMMAND(IDR_BUTTON_LINE,		OnTBButtonLine)
	ON_COMMAND(IDR_BUTTON_BOX,		OnTBButtonBox)
	ON_COMMAND(IDR_BUTTON_CIRCLE,	OnTBButtonCircle)
	ON_COMMAND(IDR_BUTTON_ZOOM_IN,	OnTBButtonZoomIn)
	ON_COMMAND(IDR_BUTTON_ZOOM_OUT,	OnTBButtonZoomOut)
	ON_COMMAND(IDR_BUTTON_PLAYER,	OnTBButtonPlayer)
	ON_COMMAND(IDR_BUTTON_TRIGGER,	OnTBButtonTrigger)
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_HSCROLL()
	ON_WM_VSCROLL()
	ON_WM_KEYDOWN()
	ON_WM_MOUSEMOVE()
	//ON_WM_SIZE()
	
END_MESSAGE_MAP()

CMainFrame::CMainFrame(){
		
	Create(NULL, "Stick Ninja: Map Editor (100%)", WS_OVERLAPPEDWINDOW | WS_VSCROLL | WS_HSCROLL, CRect(100, 100, 900, 700), NULL, MAKEINTRESOURCE(IDR_MAINFRAME));
}

int CMainFrame::OnCreate(LPCREATESTRUCT lpCreateStruct){
	
	
	
	
	if( CFrameWnd::OnCreate(lpCreateStruct) == 0){
		if (!m_ToolBar.CreateEx(this, TBSTYLE_FLAT, WS_CHILD | WS_VISIBLE | CBRS_TOP
				| CBRS_TOOLTIPS | CBRS_FLYBY | CBRS_SIZE_DYNAMIC) ||
				!m_ToolBar.LoadToolBar(IDR_TOOLBAR))
		{
			TRACE0("Failed to create toolbar\n");
			return -1;      // fail to create
		}
		
		m_xmax=m_ymax=0;
		m_stdUnitSize = m_UnitSize = 40;
		selected = -1;
		player_ground = back_ground = draw_player_ground = true;
		PenNormal.CreatePen(0, 1, RGB(0, 0, 0));
		PenSelected.CreatePen(0, 2, RGB(0, 0, 255));
		m_hscroll=0;
		m_vscroll=0;
		return 0;
	}
	return -1;
}

void CMainFrame::OnFileOpen(){
	CFileDialog FileDlg(true, ".txt", NULL, 0, "Map Text Files (*.txt)|*.txt|Map Files (*.snm)|*.snm|All Files (*.*)|*.*||");

	if(FileDlg.DoModal() == IDOK){
		//CLEAR IT
		OnEditClearAll();
		ifstream pFile(FileDlg.GetFileName());
		if(pFile != NULL){
			string temp;
			int StarCount=-1;
			double m_ymaxUnits;
			DrawObject NewObj;
			PlayerObject NewPlyr;
			while(!pFile.eof()){
				pFile >> temp;
				if(temp == "*"){
					StarCount++;
				}
				else{
					switch(StarCount){
					case -1:
						m_xmax = atof(temp.c_str())*m_stdUnitSize;						
						pFile >> temp;
						m_ymax = atof(temp.c_str())*m_stdUnitSize;
						m_ymaxUnits = (double)m_ymax / m_stdUnitSize;
						break;
					case 0:
						MapType = atoi(temp.c_str());
						break;
					case 1:
					case 2:
						NewObj.type = atoi(temp.c_str());
						pFile >> temp;
						NewObj.player_ground = atoi(temp.c_str());
						pFile >> temp;
						NewObj.x1 = atof(temp.c_str());
						pFile >> temp;
						NewObj.y1 = m_ymaxUnits - atof(temp.c_str());
						pFile >> temp;
						NewObj.x2 = atof(temp.c_str());
						if(NewObj.type != 3){
							pFile >> temp;
							NewObj.y2 = m_ymaxUnits - atof(temp.c_str());
						}
						Drawn.push_back(NewObj);
						break;
					case 3:
						NewPlyr.Human = atoi(temp.c_str());
						pFile >> temp;
						NewPlyr.body_type = atoi(temp.c_str());
						pFile >> temp;
						NewPlyr.ai_level = atoi(temp.c_str());
						pFile >> temp;
						NewPlyr.x = atof(temp.c_str());
						pFile >> temp;
						NewPlyr.y = m_ymaxUnits - (atof(temp.c_str()) - 3.33);
						Players.push_back(NewPlyr);
						break;
					case 4:
						NewObj.type = atoi(temp.c_str());
						pFile >> temp;
						NewObj.player_ground = atoi(temp.c_str());
						pFile >> temp;
						NewObj.x1 = atof(temp.c_str());
						pFile >> temp;
						NewObj.y1 = m_ymaxUnits - atof(temp.c_str());
						pFile >> temp;
						NewObj.x2 = atof(temp.c_str());
						if(NewObj.type != 3){
							pFile >> temp;
							NewObj.y2 = m_ymaxUnits - atof(temp.c_str());
						}
						Drawn.push_back(NewObj);
						break;
					default:
						break;
					}
				}
			}
		}
		pFile.close();
	}
}

void CMainFrame::OnFileSave(){
	CFileDialog FileDlg(false, ".txt", NULL, 0, "Map Text Files (*.txt)|*.txt|Map Files (*.snm)|*.snm|All Files (*.*)|*.*||");

	double m_xmaxUnits = (double)m_xmax/m_stdUnitSize;
	double m_ymaxUnits = (double)m_ymax/m_stdUnitSize;

	if(FileDlg.DoModal() == IDOK){
		ofstream pFile(FileDlg.GetFileName());
		if(pFile != NULL){
			if(!Drawn.empty()){
				int i;

				pFile << m_xmaxUnits << " " << m_ymaxUnits << "\n*\n" << MapType << "\n*\n";
				for(i=0; i<Drawn.size(); i++){
					if(Drawn[i].player_ground == true && Drawn[i].type != 4){
						pFile << Drawn[i].type << " " << Drawn[i].player_ground << " " << Drawn[i].x1
							  << " " << fabs(m_ymaxUnits-Drawn[i].y1) << " " << Drawn[i].x2;
						if(Drawn[i].type == 3)
							pFile << endl;
						else
							pFile << " " << fabs(m_ymaxUnits-Drawn[i].y2) << endl;
					}
				}
				pFile << "*\n";
				for(i=0; i<Drawn.size(); i++){
					if(Drawn[i].player_ground == false && Drawn[i].type != 4){
						pFile << Drawn[i].type << " " << Drawn[i].player_ground << " " << Drawn[i].x1
							  << " " << fabs(m_ymaxUnits-Drawn[i].y1) << " " << Drawn[i].x2;
						if(Drawn[i].type == 3)
							pFile << endl;
						else
							pFile << " " << fabs(m_ymaxUnits-Drawn[i].y2) << endl;
					}
				}
				pFile << "*\n";
				for(i=0; i<Players.size(); i++){
					pFile << Players[i].Human << " " << Players[i].body_type << " " << Players[i].ai_level << " " << Players[i].x << " " << fabs(m_ymaxUnits-Players[i].y)+3.33 << endl;
				}
				pFile << "*\n";
				for(i=0; i<Drawn.size(); i++){
					if(Drawn[i].type == 4){
						pFile << Drawn[i].type << " " << Drawn[i].player_ground << " " << Drawn[i].x1
							  << " " << fabs(m_ymaxUnits-Drawn[i].y1) << " " << Drawn[i].x2 << " " << fabs(m_ymaxUnits-Drawn[i].y2) << endl;
					}
				}
			}
		}
	}
}


void CMainFrame::OnFileNew(){
	
	MyDialog dlg(this);		
	if(dlg.DoModal()==IDOK){
		OnEditClearAll();

		MapType=dlg.m_maptype;

		switch(dlg.m_mapsize){
			case 0:
				m_ymax=14*m_stdUnitSize;
				m_xmax=20*m_stdUnitSize;
				break;
			case 1:
				m_ymax=14*m_stdUnitSize;
				m_xmax=26*m_stdUnitSize;
				break;
			case 2:
				m_ymax=14*m_stdUnitSize;
				m_xmax=41*m_stdUnitSize;
				break;
			case 3:
				m_xmax=dlg.m_width*m_stdUnitSize;
				m_ymax=dlg.m_height*m_stdUnitSize;
				break;
		}
	}
	ClearMe();
}

void CMainFrame::OnEditUndo(){
	
	if(!Undo.empty()){
		if(Undo.back() == 0){
			Redo.push_back(Undo.back());
			Undo.pop_back();
			RedoDrawn.push_back(Drawn.back());
			Drawn.pop_back();
		}
		else{
			Redo.push_back(Undo.back());
			Undo.pop_back();
			RedoPlayers.push_back(Players.back());
			Players.pop_back();
		}
		ClearMe();
	}
}

void CMainFrame::OnEditRedo(){
	if(!Redo.empty()){
		if(Redo.back() == 0){
			Undo.push_back(Redo.back());
			Redo.pop_back();
			Drawn.push_back(RedoDrawn.back());
			RedoDrawn.pop_back();
		}
		else{
			Undo.push_back(Redo.back());
			Redo.pop_back();
			Players.push_back(RedoPlayers.back());
			RedoPlayers.pop_back();
		}		
		ClearMe();
	}
}

void CMainFrame::OnEditClearAll(){
	Drawn.clear();
	Players.clear();
	Undo.clear();
	Redo.clear();
	RedoDrawn.clear();
	RedoPlayers.clear();
	ClearMe();

}

void CMainFrame::OnViewBackGround(){
	back_ground = !back_ground;
	ClearMe();
}

void CMainFrame::OnViewPlayerGround(){
	player_ground = !player_ground;
	ClearMe();
}

void CMainFrame::OnLayerPlayerGround(){
	draw_player_ground = !draw_player_ground;
	ClearMe();
}

void CMainFrame::OnLayerBackGround(){
	draw_player_ground = !draw_player_ground;
	ClearMe();
}

void CMainFrame::OnUpdateViewPlayerGround(CCmdUI* pCmdUI){
	pCmdUI->SetCheck(player_ground);
}

void CMainFrame::OnUpdateViewBackGround(CCmdUI* pCmdUI){
	pCmdUI->SetCheck(back_ground);
}

void CMainFrame::OnUpdateLayerBackGround(CCmdUI* pCmdUI){
	pCmdUI->SetCheck(!draw_player_ground);
}

void CMainFrame::OnUpdateLayerPlayerGround(CCmdUI* pCmdUI){
	pCmdUI->SetCheck(draw_player_ground);
}

void CMainFrame::OnPaint(){	
	CClientDC dc(this);
	CRect rc;
	GetClientRect(&rc);
	CRect eRect;
	if(rc.Height()>m_ymax-m_vscroll){
		eRect.left=0;
		eRect.right=rc.right;
		eRect.top=m_ymax-m_vscroll;
		eRect.bottom=rc.bottom;	
		dc.FillSolidRect(eRect, RGB(150, 150, 150));
	}
	if(rc.Width()>m_xmax-m_hscroll){
		eRect.left=m_xmax-m_hscroll;
		eRect.right=rc.right;
		eRect.top=0;
		eRect.bottom=min(rc.bottom,m_ymax);	
		dc.FillSolidRect(eRect, RGB(150, 150, 150));
	}
	ReDraw();
}

void CMainFrame::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags){
	if(m_Tool == TB_SELECT){
		if(selected != -1){			
			if(DrawnSelected){
				switch(nChar){
					case VK_UP:
						Drawn[selected].y1=Drawn[selected].y1-.1;
						if(Drawn[selected].type != 3){
							Drawn[selected].y2=Drawn[selected].y2-.1;
						}
						break;
					case VK_DOWN:
						Drawn[selected].y1=Drawn[selected].y1+.1;
						if(Drawn[selected].type != 3){
							Drawn[selected].y2=Drawn[selected].y2+.1;
						}
						break;
					case VK_RIGHT:
						Drawn[selected].x1=Drawn[selected].x1+.1;
						if(Drawn[selected].type != 3){
							Drawn[selected].x2=Drawn[selected].x2+.1;
						}
						break;
					case VK_LEFT:
						Drawn[selected].x1=Drawn[selected].x1-.1;
						if(Drawn[selected].type != 3){
							Drawn[selected].x2=Drawn[selected].x2-.1;
						}
						break;
					case VK_DELETE:
						Drawn.erase(Drawn.begin()+selected, Drawn.begin()+selected+1);									
						selected=-1;
						break;
					default:
						break;
				}
			}
			else{
				switch(nChar){
					case VK_UP:
						Players[selected].y -= .1;
						break;
					case VK_DOWN:
						Players[selected].y += .1;
						break;
					case VK_RIGHT:
						Players[selected].x += .1;
						break;
					case VK_LEFT:
						Players[selected].x -= .1;
						break;
					case VK_DELETE:
						Players.erase(Players.begin() + selected, Players.begin() + selected + 1);						
						selected = -1;
						break;
					default:
						break;
				}
			}
			ClearMe();
		}
	}
}

void CMainFrame::ReDraw(){
	CClientDC dc(this);		
	CPoint start, end;
	CRect rc;
	GetClientRect(&rc);
	
	if(rc.Width()+m_hscroll>m_xmax){
		m_hscroll = max(m_xmax - rc.Width(),0);
		SetScrollPos(SB_HORZ, (float)m_hscroll/m_xmax*100);
	}
	if(rc.Height()+m_vscroll>m_ymax){
		m_vscroll = max(m_ymax - rc.Height(),0);
		SetScrollPos(SB_VERT, (float)m_vscroll/m_ymax*100);
	}

	for(int i=0; i < Drawn.size(); i++){
		if( (Drawn[i].player_ground == player_ground && player_ground != false) || 
			(Drawn[i].player_ground != back_ground && back_ground != false)){
			switch(Drawn[i].type){
				case 1:
					start.x = floor(Drawn[i].x1 * m_UnitSize-m_hscroll);
					start.y = floor(Drawn[i].y1 * m_UnitSize-m_vscroll);
					end.x = floor(Drawn[i].x2 * m_UnitSize-m_hscroll);
					end.y = floor(Drawn[i].y2 * m_UnitSize-m_vscroll);
					if(m_Tool==TB_SELECT && i==selected && DrawnSelected){
						dc.SelectObject(PenSelected);
						//BigPix(Drawn[i].x1*m_UnitSize-m_hscroll,Drawn[i].y1*m_UnitSize-m_vscroll);
						//BigPix(Drawn[i].x2*m_UnitSize-m_hscroll,Drawn[i].y2*m_UnitSize-m_vscroll);
					}
					else{
						dc.SelectObject(PenNormal);
					}
					dc.MoveTo(start);
					dc.LineTo(end);
					break;
				case 2:
					start.x = floor(Drawn[i].x1 * m_UnitSize);
					start.y = floor(Drawn[i].y1 * m_UnitSize);
					end.x = floor(Drawn[i].x2 * m_UnitSize);
					end.y = floor(Drawn[i].y2 * m_UnitSize);
					if(m_Tool==TB_SELECT && i==selected && DrawnSelected){
						dc.SelectObject(PenSelected);
						//BigPix(Drawn[i].x1*m_UnitSize-m_hscroll,Drawn[i].y1*m_UnitSize-m_vscroll);
						//BigPix(Drawn[i].x2*m_UnitSize-m_hscroll,Drawn[i].y2*m_UnitSize-m_vscroll);
						//BigPix(Drawn[i].x1*m_UnitSize-m_hscroll,Drawn[i].y2*m_UnitSize-m_vscroll);
						//BigPix(Drawn[i].x2*m_UnitSize-m_hscroll,Drawn[i].y1*m_UnitSize-m_vscroll);
					}
					else{
						dc.SelectObject(PenNormal);
					}
					dc.MoveTo(start.x-m_hscroll, start.y-m_vscroll);
					dc.LineTo(start.x-m_hscroll, end.y-m_vscroll);
					dc.LineTo(end.x-m_hscroll, end.y-m_vscroll);
					dc.LineTo(end.x-m_hscroll, start.y-m_vscroll);
					dc.LineTo(start.x-m_hscroll, start.y-m_vscroll);
					break;
				case 3:				
					if(m_Tool==TB_SELECT && i==selected && DrawnSelected){
						dc.SelectObject(PenSelected);
						//BigPix(Drawn[i].x1*m_UnitSize-m_hscroll,Drawn[i].y1*m_UnitSize-m_vscroll);
						//BigPix((Drawn[i].x2+Drawn[i].x1)*m_UnitSize-m_hscroll,Drawn[i].y1*m_UnitSize-m_vscroll);
						//BigPix((Drawn[i].x1-Drawn[i].x2)*m_UnitSize-m_hscroll,Drawn[i].y1*m_UnitSize-m_vscroll);
						//BigPix((Drawn[i].x2+Drawn[i].x1)*m_UnitSize-m_hscroll,Drawn[i].y1*m_UnitSize-m_vscroll);
						//BigPix(Drawn[i].x1*m_UnitSize-m_hscroll,(Drawn[i].y1+Drawn[i].x2)*m_UnitSize-m_vscroll);
						//BigPix(Drawn[i].x1*m_UnitSize-m_hscroll,(Drawn[i].y1-Drawn[i].x2)*m_UnitSize-m_vscroll);
					}
					else{
						dc.SelectObject(PenNormal);
					}
					dc.MoveTo(floor((Drawn[i].x1+Drawn[i].x2) * m_UnitSize-m_hscroll),floor(Drawn[i].y1 * m_UnitSize)-m_vscroll);
					dc.AngleArc(floor(Drawn[i].x1 * m_UnitSize-m_hscroll),
								floor(Drawn[i].y1 * m_UnitSize-m_vscroll),
								floor(Drawn[i].x2 * m_UnitSize),
								0,360);
					break;
				case 4:
					start.x = Drawn[i].x1 * m_UnitSize - m_hscroll;
					start.y = Drawn[i].y1 * m_UnitSize - m_vscroll;
					end.x = Drawn[i].x2 * m_UnitSize - m_hscroll;
					end.y = Drawn[i].y2 * m_UnitSize - m_vscroll;
					if(m_Tool == TB_SELECT && i == selected && DrawnSelected){
						DrawTrigger(start, end, 1);
						//BigPix(start.x, start.y);
						//BigPix(start.x, end.y);
						//BigPix(end.x, start.y);
						//BigPix(end.x, end.y);
					}
					else{
						DrawTrigger(start, end, 0);
					}
					break;
				default:
					break;
			}
		}
	}
	for(i = 0; i < Players.size(); i++){
		CPoint temp;
		temp.x = Players[i].x * m_UnitSize - m_hscroll;
		temp.y = Players[i].y * m_UnitSize - m_vscroll;
		if(m_Tool == TB_SELECT && selected == i && !DrawnSelected){
			DrawPlayerBox(temp, 1);
			//BigPix((Players[i].x * m_UnitSize) - m_UnitSize - m_hscroll, (Players[i].y * m_UnitSize) - (5 * m_UnitSize) - m_vscroll);
			//BigPix((Players[i].x * m_UnitSize) - m_UnitSize - m_hscroll, (Players[i].y * m_UnitSize) - m_vscroll);
			//BigPix((Players[i].x * m_UnitSize) + m_UnitSize - m_hscroll, (Players[i].y * m_UnitSize) - (5 * m_UnitSize) - m_vscroll);
			//BigPix((Players[i].x * m_UnitSize) + m_UnitSize - m_hscroll, (Players[i].y * m_UnitSize) - m_vscroll);
		}
		else{
			DrawPlayerBox(temp, 0);	
		}
	}
}

void CMainFrame::OnDestroy(){
	if (MessageBox("Do you want to save before exiting?", "Save Current Map", MB_ICONQUESTION | MB_YESNO) == IDYES)
		OnFileSave();
}

void CMainFrame::OnTBButtonSelect()	{m_Tool = TB_SELECT;}
void CMainFrame::OnTBButtonLine()	{m_Tool = TB_LINE;}
void CMainFrame::OnTBButtonBox()	{m_Tool = TB_BOX;}
void CMainFrame::OnTBButtonCircle()	{m_Tool = TB_CIRCLE;}
void CMainFrame::OnTBButtonPlayer()	{	
	MyDialog1 dlg(this);		
	if(dlg.DoModal()==IDOK){
		if(dlg.m_playertype){
			temp_player_human = false;
		}
		else{
			temp_player_human = true;
		}
		temp_player_ai_level = dlg.m_playerai;			
		temp_player_type = dlg.m_playertype;
	}
	ClearMe();	
	m_Tool = TB_PLAYER;
}
void CMainFrame::OnTBButtonTrigger()	{m_Tool = TB_TRIGGER;}
void CMainFrame::OnTBButtonZoomIn()	{
	CString temp1;
	char temp2[5];
	double a;

	if(m_UnitSize < 80)
		m_UnitSize += 10;

	ClearMe();

	a = double(m_UnitSize) / double(m_stdUnitSize) * 100;
	itoa(a, temp2, 10);
	temp1 = "Stick Ninja: Map Editor (" + CString(temp2) + "%)";
	SetWindowText(temp1);
}
void CMainFrame::OnTBButtonZoomOut(){
	CString temp1;
	char temp2[5];
	double a;

	if(m_UnitSize > 10)
		m_UnitSize -= 10;

	ClearMe();

	a = double(m_UnitSize) / double(m_stdUnitSize) * 100;
	itoa(a, temp2, 10);
	temp1 = "Stick Ninja: Map Editor (" + CString(temp2) + "%)";
	SetWindowText(temp1);
}

void CMainFrame::OnLButtonDown(UINT nFlags, CPoint point){
	CFrameWnd::OnLButtonDown(nFlags, point);
	m_StartPoint = point;	
}

void CMainFrame::BigPix(int x, int y){
	CClientDC dc(this);
	dc.SetPixel(x-1,y-1,RGB(255, 0, 0));
	dc.SetPixel(x,y-1,RGB(255, 0, 0));
	dc.SetPixel(x+1,y-1,RGB(255, 0, 0));
	dc.SetPixel(x-1,y,RGB(255, 0, 0));
	dc.SetPixel(x,y,RGB(255, 0, 0));
	dc.SetPixel(x+1,y,RGB(255, 0, 0));
	dc.SetPixel(x-1,y+1,RGB(255, 0, 0));
	dc.SetPixel(x,y+1,RGB(255, 0, 0));
	dc.SetPixel(x+1,y+1,RGB(255, 0, 0));
}

void CMainFrame::OnLButtonUp(UINT nFlags, CPoint point){
	CFrameWnd::OnLButtonDown(nFlags, point);
	CClientDC dc(this);
	ClearMe();

	double a,t;
	CPoint k;

	m_StartPoint.x += m_hscroll;
	m_StartPoint.y += m_vscroll;
	point.x += m_hscroll;
	point.y += m_vscroll;

	int i, x, y, counter = 0,
		diffx = abs(m_StartPoint.x - point.x),		// diffx and diffy are used for when SHIFT is held down.
		diffy = abs(m_StartPoint.y - point.y);		// When SHIFT is held down, the x and y coordinates of the end point
	DrawObject temp;									//  are set equal to each other, creating a 45 degree angle line.
	PlayerObject player;								// Only applies to line drawing, not scribble.
	
	if((m_UnitSize / m_stdUnitSize) > 1)
		a = m_stdUnitSize / m_UnitSize;
	else
		a = m_UnitSize / m_stdUnitSize;

	if(((!draw_player_ground && back_ground) || (draw_player_ground && player_ground)) && (point.x<m_xmax-m_hscroll && point.y<m_ymax-m_vscroll) && (m_StartPoint.x<m_xmax-m_hscroll && m_StartPoint.y<m_ymax-m_vscroll)){
		switch(m_Tool){
			case TB_SELECT:
				DrawnSelected = false;
				selected = -1;
				for(i = 0; i < Drawn.size(); i++){
					switch(Drawn[i].type){
					case 1:
						t = (double)((m_StartPoint.x) - Drawn[i].x1*m_UnitSize)/(Drawn[i].x2*m_UnitSize - Drawn[i].x1*m_UnitSize);
						y = Drawn[i].y1*m_UnitSize + t*(Drawn[i].y2*m_UnitSize - Drawn[i].y1*m_UnitSize) + .5;					
						if(abs(y-(m_StartPoint.y))<2 && t<=1 && t>=0){
							DrawnSelected = true;
							selected = i;
							i = Drawn.size() + 1;
						}
						break;
					case 2:
						if((abs(m_StartPoint.x - Drawn[i].x1*m_UnitSize) < 3 || abs(m_StartPoint.x - Drawn[i].x2*m_UnitSize)<3) 
							&& ((m_StartPoint.y < Drawn[i].y1*m_UnitSize && m_StartPoint.y > Drawn[i].y2*m_UnitSize) 
							|| (m_StartPoint.y > Drawn[i].y1*m_UnitSize && m_StartPoint.y < Drawn[i].y2*m_UnitSize))){
								DrawnSelected = true;
								selected = i;
								i = Drawn.size() + 1;
						}
						else if((abs(m_StartPoint.y - Drawn[i].y1*m_UnitSize)<3 || abs(m_StartPoint.y - Drawn[i].y2*m_UnitSize)<3) 
							&& ((m_StartPoint.x < Drawn[i].x1*m_UnitSize && m_StartPoint.x > Drawn[i].x2*m_UnitSize) 
							|| (m_StartPoint.x > Drawn[i].x1*m_UnitSize && m_StartPoint.x < Drawn[i].x2*m_UnitSize))){
								DrawnSelected = true;
								selected = i;
								i = Drawn.size() + 1;
						}
						break;
					case 3:
						x = Drawn[i].x1 * m_UnitSize;
						y = Drawn[i].y1 * m_UnitSize;
						t = sqrt(double((x-m_StartPoint.x)*(x-m_StartPoint.x)+(y-m_StartPoint.y)*(y-m_StartPoint.y)));
						if(abs(t-(Drawn[i].x2 * m_UnitSize)) < 3){
							DrawnSelected = true;
							selected = i;
							i = Drawn.size() + 1;
						}
						break;
					case 4:
						//if(	(Drawn[i].x1 <= m_StartPoint.x) && (m_StartPoint.x <= Drawn[i].x2) && (Drawn[i].y1 <= m_StartPoint.y) && (m_StartPoint.y <= Drawn[i].y2)){
						if(	((Drawn[i].x1 * m_UnitSize <= m_StartPoint.x) && (m_StartPoint.x <= Drawn[i].x2 * m_UnitSize))	&&
							((Drawn[i].y1 * m_UnitSize <= m_StartPoint.y) && (m_StartPoint.y <= Drawn[i].y2 * m_UnitSize))	){
							DrawnSelected = true;
							selected = i;
							i = Drawn.size() + 1;
						}
					default:
						break;
					}
				}
				if(!DrawnSelected){
					for(i = 0; i < Players.size(); i++){
						if((((Players[i].x * m_UnitSize) - m_UnitSize) <= m_StartPoint.x) && (m_StartPoint.x <= ((Players[i].x * m_UnitSize) + m_UnitSize))){
							if(((Players[i].y * m_UnitSize) - (5 * m_UnitSize) <= m_StartPoint.y) && (m_StartPoint.y <= (Players[i].y * m_UnitSize))){
								DrawnSelected = false;
								selected = i;
								i = Players.size() + 1;
							}
						}
					}
				}
				break;
			case TB_LINE:
				if(nFlags == MK_SHIFT){
					if(diffx < 20){
						// make line vertical within a threshold of 20 pixels.
						point.x = m_StartPoint.x;
					}
					else if(diffy < 20){
						// make line horizontal within a threshold of 20 pixels.
						point.y = m_StartPoint.y;
					}
					else{
						// Make line 45º relative to m_StartPoint. Match difference in y with the difference in x.
						// Turn diffy into a -1/1 coefficient to determine whether to add or subtract the new coordinate difference.
						diffy = (point.y - m_StartPoint.y) / diffy;		
						point.y = m_StartPoint.y + (diffy * diffx);
					}
				}
				if(m_StartPoint.x>point.x){
					CPoint temp_point;
					temp_point = m_StartPoint;
					m_StartPoint = point;
					point = temp_point;
				}
				else if(m_StartPoint.x == point.x && m_StartPoint.y > point.y){
					CPoint temp_point;
					temp_point = m_StartPoint;
					m_StartPoint = point;
					point = temp_point;
				}
				temp.type = 1;
				temp.x1 = (m_StartPoint.x * a) / m_UnitSize;
				temp.y1 = (m_StartPoint.y * a) / m_UnitSize;
				temp.x2 = (point.x * a) / m_UnitSize;
				temp.y2 = (point.y * a) / m_UnitSize;
				temp.player_ground = draw_player_ground;
				Drawn.push_back(temp);
				Undo.push_back(0);
				break;
			case TB_BOX:
				if(nFlags == MK_SHIFT){
					// Match difference in y with the difference in x.
					// Turn diffy into a -1/1 coefficient to determine whether to add or subtract the new coordinate difference.
					diffy = (point.y - m_StartPoint.y) / diffy;		
					point.y = m_StartPoint.y + (diffy * diffx);
				}
				if(m_StartPoint.x>point.x){
					CPoint temp_point;
					temp_point = m_StartPoint;
					m_StartPoint = point;
					point = temp_point;
				}
				else if(m_StartPoint.x == point.x && m_StartPoint.y > point.y){
					CPoint temp_point;
					temp_point = m_StartPoint;
					m_StartPoint = point;
					point = temp_point;
				}
				temp.type = 2;
				temp.x1 = (m_StartPoint.x * a) / m_UnitSize;
				temp.y1 = (m_StartPoint.y * a) / m_UnitSize;
				temp.x2 = (point.x * a) / m_UnitSize;
				temp.y2 = (point.y * a) / m_UnitSize;
				temp.player_ground = draw_player_ground;
				Drawn.push_back(temp);
				Undo.push_back(0);
				break;
			case TB_CIRCLE:
				int radius;
				radius = sqrt(double(((point.x-m_StartPoint.x)*(point.x-m_StartPoint.x)) + ((point.y-m_StartPoint.y)*(point.y-m_StartPoint.y))));
				
				//note: for circles the radius is stored in the x2 value of the DrawObject struct, y2 holds nothing
				temp.type = 3;
				temp.x1 = (m_StartPoint.x * a) / m_UnitSize;
				temp.y1 = (m_StartPoint.y * a) / m_UnitSize;
				temp.x2 = (radius * a) / m_UnitSize;
				temp.y2 = 0;
				temp.player_ground = draw_player_ground;
				Drawn.push_back(temp);
				Undo.push_back(0);
				break;
			case TB_PLAYER:
				point.x-=m_hscroll;
				point.y-=m_vscroll;
				k = FindFloor(point);
				player.x = ((k.x + m_hscroll) * a) / m_UnitSize;
				player.y = ((k.y + m_vscroll) * a) / m_UnitSize;
				player.Human = temp_player_human;
				player.body_type = temp_player_type;
				player.ai_level = temp_player_ai_level;
				Players.push_back(player);
				Undo.push_back(1);
				break;
			case TB_TRIGGER:
				if(draw_player_ground){
					temp.type = 4;
					// move startpoint to top left corner and point to bottom left.
					if(m_StartPoint.x > point.x){
						x = m_StartPoint.x;
						m_StartPoint.x = point.x;
						point.x = x;
					}
					if(m_StartPoint.y > point.y){
						y = m_StartPoint.y;
						m_StartPoint.y = point.y;
						point.y = y;
					}
					temp.x1 = (m_StartPoint.x * a) / m_UnitSize;
					temp.y1 = (m_StartPoint.y * a) / m_UnitSize;
					temp.x2 = (point.x * a) / m_UnitSize;
					temp.y2 = (point.y * a) / m_UnitSize;
					temp.player_ground = true;
					Drawn.push_back(temp);
					Undo.push_back(0);
				}
			default:
				break;
		}
	}
	else{
		
		::MessageBox(NULL,TEXT("Cannot draw on hidden layers!"),TEXT("ERROR"),MB_OK | MB_TOPMOST | MB_APPLMODAL | MB_SETFOREGROUND); 
	}
}

void CMainFrame::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar){
	CClientDC dc(this);
	CRect rc;
	GetClientRect(&rc);
		
	int nCurPos = GetScrollPos(SB_HORZ) ;
	int nPrevPos = nCurPos;
	// decide what to do for each diffrent scroll event
	switch(nSBCode)
		{
		case SB_LEFT:			nCurPos = 0;
								break;
		case SB_RIGHT:			nCurPos = GetScrollLimit(SB_HORZ)-1;
								break;
		case SB_LINELEFT:		nCurPos = max(nCurPos - 6, 0);
								break;
		case SB_LINERIGHT:		nCurPos = min(nCurPos + 6, GetScrollLimit(SB_HORZ)-1);
								break;
		case SB_PAGELEFT:		nCurPos = max(nCurPos - 25, 0);
								break;
		case SB_PAGERIGHT:		nCurPos = min(nCurPos + 25, GetScrollLimit(SB_HORZ)-1);
								break;
		case SB_THUMBTRACK:
		case SB_THUMBPOSITION:  nCurPos = nPos ;
								break;
		}		
	m_hscroll = (max(0,m_xmax-rc.Width()))*nCurPos/100;

	SetScrollPos(SB_HORZ, nCurPos);
	//ScrollWindow(nPrevPos - nCurPos, 0) ;
	CWnd::OnHScroll(nSBCode, nPos, pScrollBar);	
	ClearMe();
}

void CMainFrame::OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar){
	CClientDC dc(this);
	CRect rc;
	GetClientRect(&rc);

	int nCurPos = GetScrollPos(SB_VERT) ;
	int nPrevPos = nCurPos;
	// decide what to do for each diffrent scroll event
	switch(nSBCode)
		{
		case SB_LEFT:			nCurPos = 0;
								break;
		case SB_RIGHT:			nCurPos = GetScrollLimit(SB_VERT)-1;
								break;
		case SB_LINELEFT:		nCurPos = max(nCurPos - 6, 0);
								break;
		case SB_LINERIGHT:		nCurPos = min(nCurPos + 6, GetScrollLimit(SB_VERT)-1);
								break;
		case SB_PAGELEFT:		nCurPos = max(nCurPos - 25, 0);
								break;
		case SB_PAGERIGHT:		nCurPos = min(nCurPos + 25, GetScrollLimit(SB_VERT)-1);
								break;
		case SB_THUMBTRACK:
		case SB_THUMBPOSITION:  nCurPos = nPos;
							    break;
		}
	m_vscroll = (max(0,m_ymax-rc.Height()))*nCurPos/100;

	SetScrollPos(SB_VERT, nCurPos);
	//ScrollWindow(0, nPrevPos - nCurPos) ;
	CWnd::OnVScroll(nSBCode, nPos, pScrollBar);
	ClearMe();
}


void CMainFrame::ClearMe(){
	CClientDC dc(this);
	CRect rc;
	CRect eRect;
	GetClientRect(&rc);
	eRect.left=0;
	eRect.right=m_xmax-m_hscroll;
	eRect.top=0;
	eRect.bottom=m_ymax-m_vscroll;
	dc.FillSolidRect(eRect, RGB(255, 255, 255));
	
	if(rc.Height()>m_ymax-m_vscroll){
		eRect.left=0;
		eRect.right=rc.right;
		eRect.top=m_ymax-m_vscroll;
		eRect.bottom=rc.bottom;	
		dc.FillSolidRect(eRect, RGB(150, 150, 150));
	}
	m_ToolBar.RedrawWindow();

	// put code here to account for grey area and client drawing space.

}

void CMainFrame::TempDraw(UINT nFlags, CPoint point){
	CClientDC dc(this);
	int x,y,counter=0,
		diffx = abs(m_StartPoint.x - point.x),		// diffx and diffy are used for when SHIFT is held down.
		diffy = abs(m_StartPoint.y - point.y);		// When SHIFT is held down, the x and y coordinates of the end point
	DrawObject temp;									//  are set equal to each other, creating a 45 degree angle line.
	CPoint k;											// Only applies to line drawing, not scribble.
	// Not a good way to do it...
	ClearMe();
	ReDraw();
	if((point.x<m_xmax-m_hscroll && point.y<m_ymax-m_vscroll) && (m_StartPoint.x<m_xmax-m_hscroll && m_StartPoint.y<m_ymax-m_vscroll)){
		switch(m_Tool){
			case TB_SELECT:		
				break;
			case TB_LINE:
				if(nFlags == MK_SHIFT){
					if(diffx < 20){
						// make line vertical within a threshold of 20 pixels.
						point.x = m_StartPoint.x;
					}
					else if(diffy < 20){
						// make line horizontal within a threshold of 20 pixels.
						point.y = m_StartPoint.y;
					}
					else{
						// Make line 45º relative to m_StartPoint. Match difference in y with the difference in x.
						// Turn diffy into a -1/1 coefficient to determine whether to add or subtract the new coordinate difference.
						diffy = (point.y - m_StartPoint.y) / diffy;		
						point.y = m_StartPoint.y + (diffy * diffx);
					}
				}
				dc.MoveTo(m_StartPoint);
				dc.LineTo(point);
				break;
			case TB_BOX:
				if(nFlags == MK_SHIFT){
					// Match difference in y with the difference in x.
					// Turn diffy into a -1/1 coefficient to determine whether to add or subtract the new coordinate difference.
					diffy = (point.y - m_StartPoint.y) / diffy;		
					point.y = m_StartPoint.y + (diffy * diffx);
				}
				dc.MoveTo(m_StartPoint);
				dc.LineTo(m_StartPoint.x, point.y);
				dc.LineTo(point.x, point.y);
				dc.LineTo(point.x, m_StartPoint.y);
				dc.LineTo(m_StartPoint.x, m_StartPoint.y);
				break;
			case TB_CIRCLE:
				int radius;
				radius = sqrt(double(((point.x-m_StartPoint.x)*(point.x-m_StartPoint.x)) + ((point.y-m_StartPoint.y)*(point.y-m_StartPoint.y))));
				dc.MoveTo(m_StartPoint.x+radius,m_StartPoint.y);
				dc.AngleArc(m_StartPoint.x,m_StartPoint.y,radius,0,360);
				break;
			case TB_PLAYER:
				k = FindFloor(point);
				//k.x-=m_hscroll;
				//k.y-=m_vscroll;			
				DrawPlayerBox(k, 0);
				break;
			case TB_TRIGGER:
				if(draw_player_ground)
					DrawTrigger(m_StartPoint, point, 0);
			default:
				break;
		}
	}
}

// Mouse move.
void CMainFrame::OnMouseMove(UINT nFlags, CPoint point){
	switch(nFlags){
		case VK_LBUTTON:
			TempDraw(nFlags, point);
			break;
		default:
			break;
	}
}

void CMainFrame::OnSize(UINT nType, int cx, int cy){
CWnd::OnSize(nType,cx,cy);
if(cx+m_hscroll>m_xmax)
	m_hscroll = max(m_xmax - cx,0);
if(cy+m_vscroll>m_ymax)
	m_vscroll = max(m_ymax - cy,0);

}

CPoint CMainFrame::FindFloor(CPoint point){
	double y, yy, m, x, b;
	for(int i=0; i < Drawn.size(); i++){
		if(Drawn[i].player_ground == true && Drawn[i].type == 1){
			int X = Drawn[i].x1 * m_UnitSize - m_hscroll,
				Y = Drawn[i].y1 * m_UnitSize - m_vscroll,
				X2 = Drawn[i].x2 * m_UnitSize - m_hscroll,
				Y2 = Drawn[i].y2 * m_UnitSize - m_vscroll;
			if(X <= point.x && point.x <= X2){
				m = (double)(Y - Y2) / (double)(X - X2);
				b = Y - (m * X);
				point.y = (m * point.x) + b;
				return point;
			}
		}
	}
	point.x = -1;
	return point;
}

void CMainFrame::DrawPlayerBox(CPoint point, int p){
	if(point.x != -1){
		CClientDC dc(this);
		if(p == 0)
			dc.SelectObject(PenNormal);
		else
			dc.SelectObject(PenSelected);

		// Draws bounding box.
		dc.MoveTo(point.x - m_UnitSize, point.y);
		dc.LineTo(point.x - m_UnitSize, point.y - (5 * m_UnitSize));
		dc.LineTo(point.x + m_UnitSize, point.y - (5 * m_UnitSize));
		dc.LineTo(point.x + m_UnitSize, point.y);
		dc.LineTo(point.x - m_UnitSize, point.y);
	
		// Draws Player Representation.
		dc.MoveTo(point.x+(m_UnitSize / 2), point.y - (4 * m_UnitSize));
		dc.AngleArc(point.x, point.y - (4 * m_UnitSize), (m_UnitSize / 2), 0, 360);
		dc.MoveTo(point.x, point.y - (3.5 * m_UnitSize));
		dc.LineTo(point.x, point.y - (1.5 * m_UnitSize));
		dc.MoveTo(point.x - (0.75 * m_UnitSize), point.y - (3 * m_UnitSize));
		dc.LineTo(point.x + (0.75 * m_UnitSize), point.y - (3 * m_UnitSize));
		dc.MoveTo(point.x, point.y - (1.5 * m_UnitSize));
		dc.LineTo(point.x - (0.75 * m_UnitSize), point.y - (0.25 * m_UnitSize));
		dc.MoveTo(point.x, point.y - (1.5 * m_UnitSize));
		dc.LineTo(point.x + (0.75 * m_UnitSize), point.y - (0.25 * m_UnitSize));
	}
}

void CMainFrame::DrawTrigger(CPoint Start, CPoint End, int p){
	CClientDC dc(this);
	if(p == 0)
		dc.SelectObject(PenNormal);
	else
		dc.SelectObject(PenSelected);

	int minx, maxx, miny, maxy;

	minx = Start.x;
	maxx = End.x;
	miny = Start.y;
	maxy = End.y;

	if(Start.x > End.x){
		minx = End.x;
		maxx = Start.x;
	}
	if(Start.y > End.y){
		miny = End.y;
		maxy = Start.y;
	}

	// Draw bounding box.
	dc.MoveTo(Start);
	dc.LineTo(Start.x, End.y);
	dc.LineTo(End);
	dc.LineTo(End.x, Start.y);
	dc.LineTo(Start);

	// Draw crosshatching.
	for(int i=minx+5; i<maxx; i+=5){
		dc.MoveTo(i, miny);
		dc.LineTo(i, maxy);
	}
	for(i=miny+5; i<maxy; i+=5){
		dc.MoveTo(minx, i);
		dc.LineTo(maxx, i);
	}
}




CMapEditorApp RunThatBitch;