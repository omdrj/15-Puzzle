
// puzzleDlg.cpp : implementation file
//

#include "stdafx.h"
#include "puzzle.h"
#include "puzzleDlg.h"
#include "afxdialogex.h"
#include "afxwin.h"
#include <time.h>
#include <conio.h>
using namespace Mytree;
#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// CpuzzleDlg dialog




CpuzzleDlg::CpuzzleDlg(CWnd* pParent /*=NULL*/)
	: CDialogEx(CpuzzleDlg::IDD, pParent)
	, m_timer(_T(""))
	, m_pmove(_T("")),state(ended)
	, m_status(_T(""))
{
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
}

void CpuzzleDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Text(pDX, IDC_Stimer, m_timer);
	DDX_Text(pDX, IDC_Smove, m_pmove);
	DDX_Control(pDX, IDC_Bpause, m_pause);
	DDX_Text(pDX, IDC_Estatus, m_status);
}

BEGIN_MESSAGE_MAP(CpuzzleDlg, CDialogEx)
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
ON_BN_CLICKED(IDC_Bstart, &CpuzzleDlg::OnBnClickedBstart)
ON_BN_CLICKED(IDC_scramble, &CpuzzleDlg::OnBnClickedscramble)
ON_BN_CLICKED(IDC_Bsolve, &CpuzzleDlg::OnBnClickedBsolve)
ON_WM_TIMER()
ON_WM_LBUTTONDOWN()
ON_BN_CLICKED(IDC_Bpause, &CpuzzleDlg::OnBnClickedBpause)
END_MESSAGE_MAP()


// CpuzzleDlg message handlers

BOOL CpuzzleDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// Set the icon for this dialog.  The framework does this automatically
	//  when the application's main window is not a dialog
	SetIcon(m_hIcon, TRUE);			// Set big icon
	SetIcon(m_hIcon, FALSE);		// Set small icon

	// TODO: Add extra initialization here

	return TRUE;  // return TRUE  unless you set the focus to a control
}

void CpuzzleDlg::OnPaint()
{
	if (IsIconic())
	{
		CPaintDC dc(this); // device context for painting

		SendMessage(WM_ICONERASEBKGND, reinterpret_cast<WPARAM>(dc.GetSafeHdc()), 0);

		// Center icon in client rectangle
		int cxIcon = GetSystemMetrics(SM_CXICON);
		int cyIcon = GetSystemMetrics(SM_CYICON);
		CRect rect;
		GetClientRect(&rect);
		int x = (rect.Width() - cxIcon + 1) / 2;
		int y = (rect.Height() - cyIcon + 1) / 2;

		// Draw the icon
		dc.DrawIcon(x, y, m_hIcon);
	}
	else
	{
		CDialogEx::OnPaint();
	}
	p1.Draw(GetDC());
}

//HCURSOR CpuzzleDlg::OnQueryDragIcon()
//{
//	return static_cast<HCURSOR>(m_hIcon);
//}

void CpuzzleDlg::OnBnClickedBstart()
{
	CString tmp="";
	SetTimer(1,1000,NULL);
	time1.SetSvalue(0);
	state=playing;
	p1.mcounter=0;
	UpdateData(0);
}

void CpuzzleDlg::OnBnClickedscramble()
{
	KillTimer(1);
	time1.SetSvalue(0);
	state=ended;
	p1.scrambling(50,GetDC());
}

void CpuzzleDlg::OnBnClickedBsolve()
{
	Tree t1(p1);
	node puz;
	//for(int i=0;i<16;i++)
	puz.data=p1;
	string s="",t="";
	int row[5]={1,2,3,4,0},row2[5]={5,6,7,8,0},count=0;
	m_status="";
	while(!puz.data.issolved())
	{
		m_pmove.Format("time of try:%d",count);
		m_status.AppendFormat("\r\ntime of try:%d",count);
		UpdateData(0);
		if(count!=0)
		{
			s+=t=puz.data.scrambling(20,NULL);
			m_status+=("\r\nStep 0:"+t).c_str();

		}
		if(count==10)
		{	
			AfxMessageBox("not solved");
			return;
		}
		count++;
		for(int i=0;i<2-puz.data.GetEmpty().y;i++)
			t+='2';
		s+=t;
		m_status+=("\r\nStep 1:"+t).c_str();
		UpdateData(0);
		puz.data.moves(t);
		s+=t=t1.buildNrow(&puz,1,3,3,row,20);
			//t1.deleter(t1.Getfirst());
			m_status+=("\r\nStep 2:"+t).c_str();
			UpdateData(0);
			puz.data.moves(t);
		s+=t=(t1.buildNrow(&puz,0,2,2,row,20));
			//t1.deleter(t1.Getfirst());
			m_status+=("\r\nStep 3:"+t).c_str();
			UpdateData(0);
			puz.data.moves(t);
		s+=t=t1.buildTrow(&puz,0,1,0,20);
			//t1.deleter(t1.Getfirst());
			m_status+=("\r\nStep 4:"+t).c_str();
			UpdateData(0);
			puz.data.moves(t);
		t="";
		for(int i=0;i<2-puz.data.GetEmpty().y;i++)
			t+='2';
		m_status+=("\r\nStep 5:"+t).c_str();
			UpdateData(0);
			s+=t;
			puz.data.moves(t);
		s+=t=t1.buildNrow(&puz,1,3,3,row2,15);
			//t1.deleter(t1.Getfirst());
			puz.data.moves(t);
			m_status+=("\r\nStep 6:"+t).c_str();
			UpdateData(0);
		s+=t=t1.buildTrow(&puz,1,2,1,20);
			//t1.deleter(t1.Getfirst());
			puz.data.moves(t);
			m_status+=("\r\nStep 7:"+t).c_str();
			UpdateData(0);
		s+=t=t1.build(&puz,2,3,30);
			//t1.deleter(t1.Getfirst());
			m_status+=("\r\nStep 8:"+t).c_str();
			UpdateData(0);
			puz.data.moves(t);

	}
	for(int i=0;i<s.length();i++)
		{
			if(s[i]!=' ')
			{
				p1.move(s[i]-'0');
				p1.Draw(GetDC());
				Sleep(1000);
			}
		}
	AfxMessageBox(s.c_str());
	state=ended;
	KillTimer(1);
}

void CpuzzleDlg::OnTimer(UINT_PTR nIDEvent)
{
	time1++;
	m_timer.Format("%d:%d:%d %d",time1.Gethour(),time1.Getmin(),time1.Getsec(),sizeof (p1));
	UpdateData(0);
	CDialogEx::OnTimer(nIDEvent);
}

int braket(float x)
{
	if(x<0)
		return x-1;
	return x;
}
void CpuzzleDlg::OnLButtonDown(UINT nFlags, CPoint point)
{
	if(state!=playing)
		return;
	int w=75;
	CPoint d(braket((float)(point.x-50)/w)-p1.GetEmpty().x,braket((float)(point.y-50)/w)-p1.GetEmpty().y);
	if((d.x==0 ^ d.y==0) && !(d.x<-1 || d.x>1 || d.y<-1 || d.y>1))
		if(d.x==0)
			p1.move(d.y+1);
		else
			p1.move((d.x+4)%4);
	p1.Draw(GetDC());
	m_pmove.Format("Number of move:%d",p1.mcounter);
	UpdateData(0);
	if(p1.issolved())
	{
		KillTimer(1);
		CString t;
		t.Format("You solve the puzzle on %d move and in time %d:%d:%d",p1.mcounter,time1.Gethour(),time1.Getmin(),time1.Getsec());
		AfxMessageBox(t);
		state=ended;
	}

	CDialogEx::OnLButtonDown(nFlags, point);
}


void CpuzzleDlg::OnBnClickedBpause()
{
	if(state==ended)
		return;
	if(state==playing)
	{
		KillTimer(1);
		GetDC()->FillSolidRect(50,50,4*75,4*75,0x12a950);
		GetDC()->TextOutA(140,180,"Game paused");
		state=paused;
		m_pause.SetWindowTextA("resume");
	}
	else
	{
		p1.Draw(GetDC());
		SetTimer(1,1000,NULL);
		state=playing;
		m_pause.SetWindowTextA("pause");
	}
}
