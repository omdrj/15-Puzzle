
// puzzleDlg.h : header file
//

#pragma once
#include "Bpuzzle.h"
#include "afxwin.h"
#include "resource.h"
#include "MyTime.h"
#include "Tree.h"
// CpuzzleDlg dialog
class CpuzzleDlg : public CDialogEx
{
// Construction
public:
	CpuzzleDlg(CWnd* pParent = NULL);	// standard constructor

// Dialog Data
	enum { IDD = IDD_PUZZLE_DIALOG };

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV support


// Implementation
protected:
	HICON m_hIcon;
	// Generated message map functions
	virtual BOOL OnInitDialog();
	afx_msg void OnPaint();
	//afx_msg HCURSOR OnQueryDragIcon();
	DECLARE_MESSAGE_MAP();
public:
	Bpuzzle p1;
	enum {ended,paused,playing};
	int state;
	afx_msg void OnBnClickedBstart();
	CString GetTime();
	CString m_timer;
	CMyTime time1;
	afx_msg void OnBnClickedscramble();
	afx_msg void OnBnClickedBsolve();
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	CString m_pmove;
	CButton m_pause;
	afx_msg void OnBnClickedBpuse();
	CString m_status;
	afx_msg void OnBnClickedBpause();
};
