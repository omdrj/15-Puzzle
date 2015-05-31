#pragma once
#include <iostream>
#include <math.h>
using namespace std;
class CMyTime
{
	int hour;
	int min;
	int sec;
	int Svalue;
	void CalSvalue()
	{
		Svalue=hour*3600+min*60+sec;
	}
public:
	CMyTime(void)
	{
		Svalue=hour=min=sec=0;
	}
	CMyTime(CMyTime &other)
	{
		hour=other.hour;
		min=other.min;
		sec=other.sec;
		Svalue=other.Svalue;
	}
	void Pinfo()
	{
		cout<<hour<<":"<<min<<":"<<sec<<endl;
	}
	void Sethour(int h){hour=h;CalSvalue();}
	void Setmin(int m)
	{
		if (m>0&&m<60)
		{
			min=m;
			CalSvalue();
		}
	}
	void Setsec(int s)
	{
		if (s>0&&s<60)
		{
		sec=s;
		CalSvalue();
		}
	}
	void SetSvalue(int S)
	{
		Svalue=S;
		sec=S%60;
		min=(S/60)%60;
		hour=S/3600;
	}
	void operator++ ()
	{
		SetSvalue(Svalue+1);
	}
	void operator-- ()
	{
		SetSvalue(Svalue-1);
	}
	void operator+= (int a)
	{
		SetSvalue(Svalue+a);
	}
	void operator-= (int a)
	{
		SetSvalue(Svalue-a);
	}
	int Gethour(){return hour;}
	int Getmin(){return min;}
	int Getsec(){return sec;}
	CMyTime Add (const CMyTime &t2)
	{
		CMyTime t3;
		t3.SetSvalue(Svalue+t2.Svalue);
		return t3;
	}
	CMyTime Diff (const CMyTime &t2)
	{
		CMyTime t3;
		t3.SetSvalue(abs(Svalue-t2.Svalue));
		return t3;
	}
	int Compare(const CMyTime &t2)
	{
		if (Svalue<t2.Svalue)
			return -1;
		else 
			if (Svalue=t2.Svalue)
				return 0;
			else
				return 1;
	}
};
