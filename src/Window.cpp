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

void Window::onInitialize(void)
{
	setClearColor({ 10, 10, 22 });
	ostd::String server_id = "4988";
	m_settingsJson.init("settings.json");
	if (m_settingsJson.isLoaded())
		server_id = m_settingsJson.get_string("settings.server_id");
	m_job.start([this, server_id] {
		return this->run_speedtest_job(server_id);
	});
	// m_jobFinished = true;

	m_gfx.init(*this);
	m_gfx.setFont("res/RobotoMono.ttf");
	m_loadingSheet.loadFromFile("res/loading.png", m_gfx);
	ogfx::Animation::AnimationData ad;
	ad.backwards = false;
	ad.columns = 9;
	ad.rows = 4;
	ad.frame_width = 256;
	ad.frame_height = 256;
	ad.length = 36;
	ad.random = false;
	ad.still = false;
	ad.speed = 0;
	m_anim.create(ad);
	m_anim.setSpriteSheet(m_loadingSheet);
}

void Window::onFixedUpdate(double frameTime_s)
{
	if (!m_jobFinished && m_job.isReady())
	{
        ostd::JsonFile json = m_job.get();
        if (json.isLoaded())
        {
	        int64_t bandwidth = json.get_int("download.bandwidth");
	        m_data.download_speed_mbps = (bandwidth * 8) / 1000000.0f;
	        bandwidth = json.get_int("upload.bandwidth");
	        m_data.upload_speed_mbps = (bandwidth * 8) / 1000000.0f;
			m_data.ping_ms = json.get_float("ping.latency");
			m_data.server_name = json.get_string("server.name");
			m_data.server_location = json.get_string("server.location");
			m_data.server_country = json.get_string("server.country");
			m_data.server_ip = json.get_string("server.ip");
			std::filesystem::remove("tmp_json.json");
			// m_data.print();
        } //TODO: Error
        m_jobFinished = true;
    }

	if (!m_jobFinished)
		m_anim.update();

}
void Window::onRender(void)
{
	if (!m_jobFinished)
	{
		m_gfx.setFontSize(24);
		m_gfx.drawCenteredString("Running", { getWindowWidth() / 2.0f, 110 }, { 35, 100, 170 });
		m_gfx.drawCenteredString("speedtest", { getWindowWidth() / 2.0f, 140 }, { 35, 100, 170 });
		ostd::Vec2 pos;
		pos.x = (getWindowWidth() / 2.0f) - (256.0f / 2.0f);
		pos.y = (getWindowHeight() / 2.0f) - (256.0f / 2.0f);
		m_gfx.drawAnimation(m_anim, pos);
	}
	else
	{
		m_gfx.setFontSize(24);
		m_gfx.drawString("Download", { 30, 45 }, { 200, 200, 200 });
		m_gfx.drawString("Upload", { 30, 105 }, { 200, 200, 200 });
		m_gfx.drawString("Ping", { 30, 165 }, { 200, 200, 200 });

		m_gfx.setFontSize(48);
		m_gfx.drawString(ostd::String().add(m_data.download_speed_mbps, 1), { 180, 35 }, { 50, 220, 70 });
		m_gfx.drawString(ostd::String().add(m_data.upload_speed_mbps, 1), { 180, 95 }, { 220, 70, 50 });
		m_gfx.drawString(ostd::String().add(m_data.ping_ms, 2), { 180, 155 }, { 50, 70, 220 });

		m_gfx.drawString("Mbps", { 340, 35 }, { 200, 200, 50 });
		m_gfx.drawString("Mbps", { 340, 95 }, { 200, 200, 50 });
		m_gfx.drawString("ms", { 340, 155 }, { 200, 200, 50 });
	}
}

ostd::JsonFile Window::run_speedtest_job(const ostd::String& serverID)
{
	ostd::String command = "speedtest --server-id=";
	command.add(serverID).add(" --format=json-pretty > ").add(TMP_JSON_FILE_NAME);
    std::array<char, 256> buffer{};
    std::unique_ptr<FILE, decltype(&pclose)> pipe(popen(command, "r"), pclose);
    if (!pipe)
        throw std::runtime_error("popen() failed");
    while (fgets(buffer.data(), buffer.size(), pipe.get()) != nullptr);
    ostd::JsonFile json;
    json.init("tmp_json.json", false);
    return json;
}
