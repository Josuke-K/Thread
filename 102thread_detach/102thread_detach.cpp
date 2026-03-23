
#include <thread>
#include <iostream>

using namespace std;
bool is_exit = false;

void ThreadMain() {
	cout << "begin sub thread main" << this_thread::get_id() << endl;//输出子线程id
	for (int i = 0; i < 10; i++) {
		if(!is_exit) {
			break;//如果is_exit为false，跳出循环
		};
		cout << "sub thread main: " << i << endl;//输出子线程main函数的循环变量
		this_thread::sleep_for(chrono::milliseconds(1000));//线程休眠1000毫秒
	}
	cout << "end sub thread main" << this_thread::get_id() << endl;//输出子线程id
}

int main() {
	{ 
		//thread th(ThreadMain); 会出错，因为线程对象th在main函数的作用域内创建，
		// 离开作用域后会被销毁，而线程仍在运行，导致程序异常终止。
	}

	{
		thread th(ThreadMain); // 创建一个线程对象th，执行ThreadMain函数
		th.detach(); // 将线程分离，使其在后台运行，主线程不再等待它完成
		// 主线程继续执行其他任务
		// 这里可以添加一些其他的代码来模拟主线程的工作
		//缺点：主线程无法知道子线程的状态，也无法等待子线程完成，主线程退出后，子线程不一定会立即结束，
		// 可能会继续运行，导致资源泄漏等问题。
	}
	{
		thread th(ThreadMain); // 创建一个线程对象th，执行ThreadMain函数
		this_thread::sleep_for(chrono::seconds(1)); // 主线程休眠1秒，等待子线程完成
		is_exit = true; // 设置is_exit为true，通知子线程退出循环
		th.join(); // 等待子线程完成，主线程会阻塞直到子线程结束
	}
}
