#include "wtaPoint.hpp"

constexpr auto PADDING(20l);
constexpr auto DEPTH(10u);
constexpr auto ANGLE(std::numbers::pi / 6.);
constexpr auto SCALE_FACTOR(.7);

void DrawBranch(HDC hdc, const wta::iPoint_t& start, double length, double angle, UINT depth)
{
	if(!depth)
	{
		return;
	}

	wta::Point_t fna(std::cos(angle), -std::sin(angle));
	fna *= length;
	wta::Point_t fstart(start);
	fstart += fna;
	const auto end(fstart.getiPoint());
	MoveToEx(hdc, start.getx(), start.gety(), nullptr);
	LineTo(hdc, end.getx(), end.gety());

	const auto nextLength(length * SCALE_FACTOR);
	DrawBranch(hdc, end, nextLength, angle - ANGLE, depth - 1);
	DrawBranch(hdc, end, nextLength, angle + ANGLE, depth - 1);
}

void DrawFractalTree(HDC hdc, const wta::iPoint_t& dimensions)
{
	const auto length((dimensions.min() - 2. * PADDING) / 3.);
	const wta::iPoint_t start(dimensions.getx() / 2, dimensions.gety() - PADDING);
	DrawBranch(hdc, start, length, std::numbers::pi / 2., DEPTH);
}

LRESULT CALLBACK WindowProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
	static wta::iPoint_t dimensions;

	switch(msg)
	{
	case WM_DESTROY:
		PostQuitMessage(0);
		break;

	case WM_KEYDOWN:
		if(wParam == VK_ESCAPE)
		{
			PostMessageW(hwnd, WM_CLOSE, wParam, lParam);
		}
		break;

	case WM_PAINT:
	{
		PAINTSTRUCT ps{};
		auto hdc(BeginPaint(hwnd, &ps));

		RECT rc{};
		GetClientRect(hwnd, &rc);

		auto brush(static_cast<HBRUSH>(GetStockObject(BLACK_BRUSH)));
		FillRect(hdc, &rc, brush);

		auto hPen(CreatePen(PS_SOLID, 1, wta::WHITE));
		SelectObject(hdc, hPen);

		DrawFractalTree(hdc, dimensions);

		DeleteObject(hPen);
		EndPaint(hwnd, &ps);
		break;
	}

	case WM_SIZE:
		dimensions = {LOWORD(lParam), HIWORD(lParam)};
		InvalidateRect(hwnd, nullptr, TRUE);
		break;

	default:
		return DefWindowProcW(hwnd, msg, wParam, lParam);
	}

	return 0;
}

int WINAPI wWinMain(HINSTANCE hInstance, HINSTANCE, PWSTR, int nCmdShow)
{
	const WNDCLASSEXW wc
	{
		.cbSize{sizeof(WNDCLASSEXW)},
		.style{CS_HREDRAW | CS_VREDRAW},
		.lpfnWndProc{WindowProc},
		.cbClsExtra{},
		.cbWndExtra{},
		.hInstance{hInstance},
		.hIcon{LoadIconW(nullptr, IDI_APPLICATION)},
		.hCursor{LoadCursorW(nullptr, IDC_ARROW)},
		.hbrBackground{static_cast<HBRUSH>(GetStockObject(BLACK_BRUSH))},
		.lpszMenuName{nullptr},
		.lpszClassName{L"FractalTreeClass"},
		.hIconSm{}
	};

	if(!RegisterClassExW(&wc))
	{
		return EXIT_FAILURE;
	}

	const wta::iPoint_t dimensions(800, 600);
	auto hwnd(CreateWindowExW(0, wc.lpszClassName, L"Fractal Tree", WS_OVERLAPPEDWINDOW, CW_USEDEFAULT, CW_USEDEFAULT,
		dimensions.getx(), dimensions.gety(), nullptr, nullptr, hInstance, nullptr));

	if(!hwnd)
	{
		return EXIT_FAILURE;
	}

	ShowWindow(hwnd, nCmdShow);
	UpdateWindow(hwnd);

	MSG msg{};

	while(GetMessageW(&msg, nullptr, 0, 0))
	{
		TranslateMessage(&msg);
		DispatchMessageW(&msg);
	}

	return static_cast<int>(msg.wParam);
}
