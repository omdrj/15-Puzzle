#pragma once
#include "Bpuzzle.h"
namespace Mytree
{
class node
{
public:
	Bpuzzle data;
	node *up,*next[4];
	string career;
	node()
	{
		up=NULL;
		next[0]=next[1]=next[2]=next[3]=NULL;
		career=" ";
	}
};
class Tree
{

	node *first;
public:
	string build(node *tmp,int rowup,int rowdown,int floor=10)
	{
		if(IsBadReadPtr(first,1))first=tmp;
		string result=" ";
		if(floor)
		{
			bool *move=tmp->data.cheekmove(rowup,rowdown);
			for(int i=0;i<4;i++)
				if(move[i] && tmp->career[tmp->career.size()-1]!=(i+2)%4+'0')
				{
					tmp->next[i]=new node;
					tmp->next[i]->up=tmp;
					tmp->next[i]->data=tmp->data;
					if(tmp->data.issolved())
						return tmp->career;
					tmp->next[i]->data.move(i);
					tmp->next[i]->career=tmp->career;
					tmp->next[i]->career.append(to_string((_LONGLONG)i));
					if(tmp->next[i]->data.issolved())
						return tmp->next[i]->career;
					if(isrepeat(tmp->next[i]))
					{	
						delete tmp->next[i];
						continue;
					}

					result=build(tmp->next[i],rowup,rowdown,floor-1);
					if(result!=" ")
						return result;
				}
		}
			return " ";
	}
	string buildNrow(node *tmp,int rowup,int rowdown,int row,int *a,int floor=10)
	{
		if(IsBadReadPtr(first,1))first=tmp;
		string result=" ";
		if(floor)
		{
			bool *move=tmp->data.cheekmove(rowup,rowdown);
			for(int i=0;i<4;i++)
				if(move[i] && tmp->career[tmp->career.size()-1]!=(i+2)%4+'0')
				{
					tmp->next[i]=new node;
					tmp->next[i]->up=tmp;
					tmp->next[i]->data=tmp->data;
					if(!tmp->data.is1inrow(row,a))
						return tmp->career;
					tmp->next[i]->data.moveBrow(i,rowup,rowdown);
					tmp->next[i]->career=tmp->career;
					tmp->next[i]->career.append(to_string((_LONGLONG)i));
					if(!tmp->next[i]->data.is1inrow(row,a))
						return tmp->next[i]->career;
					if(isrepeat(tmp->next[i]))
					{	
						delete tmp->next[i];
						continue;
					}

					result=buildNrow(tmp->next[i],rowup,rowdown,row,a,floor-1);
					if(result!=" ")
						return result;
				}
		}
			return " ";
	}
	string buildTrow(node *tmp,int rowup,int rowdown,int row,int floor=10)
	{
		if(IsBadReadPtr(first,1))first=tmp;
		string result=" ";
		if(floor)
		{
			bool *move=tmp->data.cheekmove(rowup,rowdown);
			for(int i=0;i<4;i++)
				if(move[i] && tmp->career[tmp->career.size()-1]!=(i+2)%4+'0')
				{
					tmp->next[i]=new node;
					tmp->next[i]->up=tmp;
					tmp->next[i]->data=tmp->data;
					if(tmp->data.rowisT(row))
						return tmp->career;
					tmp->next[i]->data.moveBrow(i,rowup,rowdown);
					tmp->next[i]->career=tmp->career;
					tmp->next[i]->career.append(to_string((_LONGLONG)i));
					if(tmp->next[i]->data.rowisT(row))
						return tmp->next[i]->career;
					if(isrepeat(tmp->next[i]))
					{	
						delete tmp->next[i];
						continue;
					}

					result=buildTrow(tmp->next[i],rowup,rowdown,row,floor-1);
					if(result!=" ")
						return result;
				}
		}
			return " ";
	}
	bool isrepeat(node *main)
	{
		node *tmp=main->up;
		while(tmp)
		{
			if(main->data.campare(tmp->data))
				return 1;
			tmp=tmp->up;
		}
		return 0;
	}
	Tree(Bpuzzle d)
	{
		//first=new node;
		//cur=first;
		//first->data=d;
		//first->up=NULL;
		//first->career=" ";
	}
	node* Getfirst()
	{return first;}
	void deleter(node *tmp)
	{
		if(IsBadWritePtr(tmp,1))
			return;
		for(int i=0;i<4;i++)
			if(!IsBadWritePtr(tmp->next[i],1))
				deleter(tmp->next[i]);
		if(tmp==first)
		{first=NULL;return;}
		else
		{	
			delete tmp;
			tmp=NULL;
		}


		return;

	}
	~Tree(void)
	{
		//deleter(first);
	}
};

}