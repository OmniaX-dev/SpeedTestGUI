/*
    SpeedtestGUI - A simple info GUI for ookla's official speedtest-cli program
    Copyright (C) 2025  OmniaX-Dev

    This file is part of SpeedtestGUI.

    SpeedtestGUI is free software: you can redistribute it and/or modify
    it under the terms of the GNU General Public License as published by
    the Free Software Foundation, either version 3 of the License, or
    (at your option) any later version.

    SpeedtestGUI is distributed in the hope that it will be useful,
    but WITHOUT ANY WARRANTY; without even the implied warranty of
    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
    GNU General Public License for more details.

    You should have received a copy of the GNU General Public License
    along with SpeedtestGUI.  If not, see <https://www.gnu.org/licenses/>.
*/

#include "Window.hpp"

int main(int argc, char** argv)
{
	Window window;
	window.initialize(480, 256, "Speedtest");
	window.setIcon("res/icon.png");
	while (window.isRunning())
		window.update();
	return 0;
}
