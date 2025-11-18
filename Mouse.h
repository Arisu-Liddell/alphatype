#ifndef MOUSE_H
#define MOUSE_H

#include <queue>

class Mouse
{
	friend class MainWindow;
public:
	class Event
	{
	public:
		enum class Type
		{
			LPress,
			LRelease,
			RPress,
			RRelease,
			WheelUp,
			WheelDown,
			Move,
			Invalid
		};
	private:
		Type type;
		bool leftIsPressed;
		bool rightIsPressed;
		int x;
		int y;
	public:
		Event()
			:
			type(Type::Invalid),
			leftIsPressed(false),
			rightIsPressed(false),
			x(0),
			y(0)
		{
		}
		Event(Type type, const Mouse& parent)
			:
			type(type),
			leftIsPressed(parent.leftState),
			rightIsPressed(parent.rightState),
			x(parent.x),
			y(parent.y)
		{
		}
		bool IsValid() const
		{
			return type != Type::Invalid;
		}
		Type GetType() const
		{
			return type;
		}
		std::pair<int, int> GetPos() const
		{
			return{ x,y };
		}
		int GetPosX() const
		{
			return x;
		}
		int GetPosY() const
		{
			return y;
		}
		bool LeftIsPressed() const
		{
			return leftIsPressed;
		}
		bool RightIsPressed() const
		{
			return rightIsPressed;
		}
	};
public:
	Mouse() :x(0), y(0) {};
	Mouse(const Mouse&) = delete;
	Mouse& operator=(const Mouse&) = delete;
	void Update(void);
	std::pair<int, int> GetPos() const;
	int GetPosX() const;
	int GetPosY() const;
	bool LeftIsPressed() const;
	bool LeftIsTriggered() const;
	bool LeftIsReleased() const;
	bool RightIsPressed() const;
	bool RightIsTriggered() const;
	bool RightIsReleased() const;
	bool IsInWindow() const;
	Mouse::Event Read();
	bool IsEmpty() const
	{
		return buffer.empty();
	}
	void Flush();
private:
	void OnMouseMove(int x, int y);
	void OnMouseLeave();
	void OnMouseEnter();
	void OnLeftPressed(int x, int y);
	void OnLeftReleased(int x, int y);
	void OnRightPressed(int x, int y);
	void OnRightReleased(int x, int y);
	void OnWheelUp(int x, int y);
	void OnWheelDown(int x, int y);
	void TrimBuffer();
private:
	static constexpr unsigned int bufferSize = 4u;
	int x;
	int y;
	bool leftState = false;
	bool rightState = false;
	bool leftOldState = false;
	bool rightOldState = false;
	bool isInWindow = false;
	std::queue<Event> buffer;
};

#endif