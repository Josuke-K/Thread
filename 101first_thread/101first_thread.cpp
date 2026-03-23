/*
1.程序启动 → 运行主线程
2.主线程打印：main thread id: xxx
3.创建子线程 → 子线程开始独立运行（同时主线程也在继续）
4.主线程打印：begin wait sub thread
5.主线程执行th.join() → 主线程阻塞等待
6.子线程执行：打印开始信息 → 循环 10 次（每秒打印一次） → 打印结束信息
7.子线程执行完毕 → join()结束等待
8.主线程打印：end wait sub thread
9.程序正常退出
*/

/*
thread就是一个类，创建一个线程对象就会创建一个线程，让threadmain和main函数同时运行，
main函数中调用join()函数会阻塞等待子线程结束，子线程执行完毕后join()结束等待，主线程继续执行。
*/
#include <thread>
#include <iostream>

using namespace std;

void ThreadMain(){
	cout << "begin sub thread main" << this_thread::get_id() << endl;//输出子线程id
	for (int i = 0; i < 10; i++) {
		cout << "sub thread main: " << i << endl;//输出子线程main函数的循环变量
		this_thread::sleep_for(chrono::milliseconds(1000));//线程休眠100毫秒
	}
	cout << "end sub thread main" << this_thread::get_id() << endl;//输出子线程id
}
int main() {
	cout << "main thread id: " << this_thread::get_id() << endl;//输出主线程id

	thread th(ThreadMain);//创建一个线程对象，执行ThreadMain函数
	cout << "begin wait sub thread" << endl;
	th.join();//阻塞等待子线程结束.
	cout << "end wait sub thread" << endl;
	return 0;

}