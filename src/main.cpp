#include<iostream>
#include<qDebug>
#include<QApplication>
#include "networkWidget.h"
#include "widget.h"
int main(int argc, char *argv[])
{
	QApplication a(argc, argv);

	qDebug() << "hello\n";
	Widget s;
	networkWidget w;
	s.show();
	return a.exec();

}