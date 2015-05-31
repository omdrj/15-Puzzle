#pragma once
#include <afxdialogex.h>
#include <iostream>
#include <string>
using namespace std;
class mypoint
{
public:
	byte x;
	byte y;
	void SetPoint (int xx,int yy)
	{
		x=xx;
		y=yy;
	}
};
class Bpuzzle
{
	byte data[4][4];
	mypoint Emptycell;
public:
	byte mcounter;
	bool move(int v)
	{
		switch (v)
		{
			case 0:
				if(Emptycell.y==0)return 0;
				swap(data[Emptycell.y-1][Emptycell.x],data[Emptycell.y][Emptycell.x]);
				Emptycell.y--;
				mcounter++;
				break;
			case 1:
				if(Emptycell.x==3)return 0;
				swap(data[Emptycell.y][Emptycell.x+1],data[Emptycell.y][Emptycell.x]);
				Emptycell.x++;
				mcounter++;
				break;
			case 2:
				if(Emptycell.y==3)return 0;
				swap(data[Emptycell.y+1][Emptycell.x],data[Emptycell.y][Emptycell.x]);
				Emptycell.y++;
				mcounter++;
				break;

			case 3:
				if(Emptycell.x==0)return 0;
				swap(data[Emptycell.y][Emptycell.x-1],data[Emptycell.y][Emptycell.x]);
				Emptycell.x--;
				mcounter++;
				break;
		}
		return 1;
	}
	bool moveBrow(int v,int rowup,int rowdown)
	{
		switch (v)
		{
		case 0:
			if(Emptycell.y<=rowup)return 0;
			swap(data[Emptycell.y-1][Emptycell.x],data[Emptycell.y][Emptycell.x]);
			Emptycell.y--;
			mcounter++;
			break;
		case 1:
			if(Emptycell.x==3)return 0;
			swap(data[Emptycell.y][Emptycell.x+1],data[Emptycell.y][Emptycell.x]);
			Emptycell.x++;
			mcounter++;
			break;
		case 2:
			if(Emptycell.y>=rowdown)return 0;
			swap(data[Emptycell.y+1][Emptycell.x],data[Emptycell.y][Emptycell.x]);
			Emptycell.y++;
			mcounter++;
			break;
		case 3:
			if(Emptycell.x==0)return 0;
			swap(data[Emptycell.y][Emptycell.x-1],data[Emptycell.y][Emptycell.x]);
			Emptycell.x--;
			break;
		}
		return 1;
	}
	void moves(string &s)
	{
		for(int i=0;i<s.length();i++)
		{
			if(s[i]!=' ')
			{
				move(s[i]-'0');
			}
		}
	}
	void swap(byte &a,byte &b)
	{
		int t;
		t=a;
		a=b;
		b=t;
	}
	void Draw(CDC *pdc)
	{
		int w=75;
		if(pdc==NULL)return;
		pdc->FillSolidRect(50,50,4*w,4*w,RGB(191,242,72));
		for(int i=1;i<4;i++)
		{
			pdc->MoveTo(50+i*w,50);
			pdc->LineTo(50+i*w,50+4*w);
			pdc->MoveTo(50,50+i*w);
			pdc->LineTo(50+4*w,50+i*w);
		}
		CString tmp;
		for(int i=0;i<4;i++)
			for(int j=0;j<4;j++)
			{
				if(data[i][j]==0)continue;
				tmp.Format("%d",data[i][j]);
				pdc->TextOutA(80+j*w,80+i*w,tmp);
				pdc->TextOutA(80+j*w,80+i*w,tmp);

			}

	}
	string scrambling(int n,CDC *pdc)
	{
		string s="";
		srand(clock());
		int v,notv=-1;
		for(int i=n;i;)
		{
			v=rand()%4;
			if(v!=notv)
			{
				if(!move(v))continue;
				if(pdc!=NULL)
				{Draw(pdc);Sleep(100);}
				notv=(v+2)%4;
				i--;
				s+=to_string((_LONGLONG)v);
			}
		}
		return s; 
	}
	bool issolved()
	{
		for(int i=1;i<16;i++)
			if(data[0][i-1]!=i)return 0;
		return 1;
	}
	bool is1inrow(int row,int a[])
	{
		for(int i=0;i<5;i++)
			for(int c=0;c<4;c++)
				if(data[row][c]==a[i])return 1;
		return 0;
	}
	bool rowisT(int row)
	{
		for(int i=0;i<4;i++)
			if(data[row][i]!=4*row+i+1)return 0;
		return 1;
	}
	bool campare(Bpuzzle a)
	{
		for(int i=1;i<16;i++)
			if(data[0][i-1]!=a.data[0][i-1])return 0;
		return 1;
	}
	bool * cheekmove(int rowup,int rowdown)
	{
		bool s[4]={1,1,1,1};
		if(Emptycell.y<=rowup)s[0]=0;
		if(Emptycell.x==3)s[1]=0;
		if(Emptycell.y>=rowdown)s[2]=0;
		if(Emptycell.x==0)s[3]=0;
		return s;
	}
	mypoint GetEmpty()
	{return Emptycell;}
	Bpuzzle(void)
	{
		for(int i=1;i<16;i++)
				data[0][i-1]=i;
		data[3][3]=0;
		Emptycell.SetPoint(3,3);
		mcounter=0;
	}
	~Bpuzzle(void)
	{
	}
};

