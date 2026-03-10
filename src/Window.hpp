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

#pragma once

#include <ogfx/Image.hpp>
#include <ostd/io/IOHandlers.hpp>
#include <ostd/io/Json.hpp>
#include <ostd/ostd.hpp>
#include <ogfx/WindowBase.hpp>
#include <ogfx/BasicRenderer.hpp>
#include <ogfx/Animation.hpp>
#include <ostd/utils/Async.hpp>

#define TMP_JSON_FILE_NAME "tmp_json.json"

class Window : public ogfx::WindowBase
{
	public: struct SpeedtestData {
		float download_speed_mbps { 0 };
		float upload_speed_mbps { 0 };
		float ping_ms { 0 };
		ostd::String server_name { "" };
		ostd::String server_location { "" };
		ostd::String server_country { "" };
		ostd::String server_ip { "" };

		void print(void)
		{
			ostd::ConsoleOutputHandler out;
			out.fg(ostd::ConsoleColors::Red).p("Download Speed:").p(" ").fg(ostd::ConsoleColors::Green).p(download_speed_mbps, 2).fg(ostd::ConsoleColors::Blue).p(" Mbps").nl();
			out.fg(ostd::ConsoleColors::Red).p("Upload Speed:").p(" ").fg(ostd::ConsoleColors::Green).p(upload_speed_mbps, 2).fg(ostd::ConsoleColors::Blue).p(" Mbps").nl();
			out.fg(ostd::ConsoleColors::Red).p("Ping:").p(" ").fg(ostd::ConsoleColors::Green).p(ping_ms, 2).fg(ostd::ConsoleColors::Blue).p(" ms").nl();
			out.fg(ostd::ConsoleColors::Red).p("Server name:").p(" ").fg(ostd::ConsoleColors::Green).p(server_name).nl();
			out.fg(ostd::ConsoleColors::Red).p("Server location:").p(" ").fg(ostd::ConsoleColors::Green).p(server_location).nl();
			out.fg(ostd::ConsoleColors::Red).p("Server country:").p(" ").fg(ostd::ConsoleColors::Green).p(server_country).nl();
			out.fg(ostd::ConsoleColors::Red).p("Server IP:").p(" ").fg(ostd::ConsoleColors::Green).p(server_ip).nl();
			out.nl().reset();
		}
	};

	public:
		void onInitialize(void) override;
		void onFixedUpdate(double frameTime_s) override;
		void onRender(void) override;

	private:
		ostd::JsonFile run_speedtest_job(const ostd::String& serverID);

	private:
		bool m_jobFinished { false };
		SpeedtestData m_data;
		ostd::JsonFile m_settingsJson;
		ogfx::BasicRenderer2D m_gfx;
		ogfx::Image m_loadingSheet;
		ogfx::Animation m_anim;

		ostd::AsyncJob<ostd::JsonFile> m_job;
};
