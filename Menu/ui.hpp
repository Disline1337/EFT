#pragma once
#include <memory>
#include <string>
#include <unordered_map>

#include "FGUI/misc/builder.hpp"
#include "SDK/Vector.h"
#include "Utils/Utils.hpp"
#include "SDK/Color4.h"
#include "Render/Render.hpp"

namespace plusminus::ui
{
	static bool init = false;
	static FGUI::CBuilder ptrnBuilder;

	namespace vars
	{
		inline std::shared_ptr<FGUI::CContainer> Container;
		inline std::shared_ptr<FGUI::CTabPanel> Tabs;

		inline std::unordered_map<std::string, std::shared_ptr<FGUI::CCheckBox>> checkBoxes;
		inline std::unordered_map<std::string, std::shared_ptr<FGUI::CButton>> buttons;
		inline std::unordered_map<std::string, std::shared_ptr<FGUI::CSlider>> sliders;
		inline std::unordered_map<std::string, std::shared_ptr<FGUI::CComboBox>> comboBoxes;
		inline std::unordered_map<std::string, std::shared_ptr<FGUI::CColorPicker>> colorPickers;
		inline std::unordered_map<std::string, std::shared_ptr<FGUI::CContainer>> groupBoxes;
		inline std::unordered_map<std::string, std::shared_ptr<FGUI::CKeyBinder>> keybinders;
		inline std::unordered_map<std::string, std::shared_ptr<FGUI::CTextBox>> textBoxes;
		inline std::unordered_map<std::string, std::shared_ptr<FGUI::CLabel>> labels;
	}

	inline bool is_menu_open()
	{
		return vars::Container->GetState();
	}

	inline bool get_bool(std::string name)
	{
		if (vars::checkBoxes.contains(name))
			return vars::checkBoxes[name]->GetState();

		//printf("[checkbox] %s\n", name.c_str());

		return false;
	}

	inline std::size_t get_combobox(std::string name)
	{
		if (vars::comboBoxes.contains(name))
			return vars::comboBoxes[name]->GetIndex();

		//printf("[combo] %s\n", name.c_str());

		return 0;
	}

	inline float get_float(std::string name)
	{
		if (vars::sliders.contains(name))
			return vars::sliders[name]->GetValue();

		//printf("[slider] %s\n", name.c_str());

		return 0.0f;
	}

	inline std::string get_text(std::string name)
	{
		if (vars::textBoxes.contains(name))
			return vars::textBoxes[name]->GetText();

		//printf("[text] %s\n", name.c_str());

		return "";
	}

	inline Color4 get_color(std::string name)
	{
		if (vars::colorPickers.contains(name))
		{
			auto clr = vars::colorPickers[name]->GetColor();
			return Color4(clr.m_ucRed, clr.m_ucGreen, clr.m_ucBlue, clr.m_ucAlpha);
		}

		//printf("[color] %s\n", name.c_str());

		return Color4(255, 255, 255, 255.0f);
	}

	inline std::uint32_t get_keybind(std::string name)
	{
		if (vars::keybinders.contains(name))
			return vars::keybinders[name]->GetKey();

		printf("[keybind] %s\n", name.c_str());

		return 0;
	}

	enum class Tabs : int
	{
		Combat,
		Visual,
		Misc
	};

	namespace wrapper
	{
		static int currentY = 35;

		inline void reset_height()
		{
			currentY = 35;
		}

		inline void create_window(std::string name, Vector2 position, Vector2 size, std::uint32_t menu_key)
		{
			ptrnBuilder.Widget(vars::Container).Title(name).Position(position.x, position.y).Size(size.x, size.y).Key(menu_key).Font(("Tahoma"), 12, true, 1);
		}

		inline void button(std::string name, std::function<void()> callback, Vector2 position, Tabs tab = Tabs::Visual)
		{
			vars::buttons[name] = std::make_shared<FGUI::CButton>();
			ptrnBuilder.Widget(vars::buttons[name]).Title(name).Position(position.x, currentY + position.y).Font(("Tahoma"), 11).Medium(vars::Tabs, (int)tab).Callback(callback).SpawnIn(vars::Container, false);
			currentY += 25;
		}

		inline void checkbox(std::string name, Vector2 position, Tabs tab = Tabs::Visual, bool keybind = false, bool colorpick = false, Vector2 cppos = Vector2(0, 0))
		{
			auto text_size = CRender::get_text_size(StringConverter::ToUnicode(name), 11.0f);
			vars::checkBoxes[name] = std::make_shared<FGUI::CCheckBox>();
			auto cb = ptrnBuilder.Widget(vars::checkBoxes[name]).Title(name).Position(position.x, position.y + currentY).Font(("Tahoma"), 11).Medium(vars::Tabs, (int)tab).SpawnIn(vars::Container, false);
			if (colorpick)
			{
				
				vars::colorPickers[name] = std::make_shared<FGUI::CColorPicker>();
				ptrnBuilder.Widget(vars::colorPickers[name]).Title(name + (" color")).Position(text_size.x  + 25.0f + position.x + cppos.x, currentY + position.y).Font(("Tahoma"), 11).Medium(vars::Tabs, (int)tab).SpawnIn(vars::Container, false);
			}
			currentY += 20;
			if (keybind)
			{
				vars::keybinders[name + (" bind")] = std::make_shared<FGUI::CKeyBinder>();
				ptrnBuilder.Widget(vars::keybinders[name + (" bind")]).Title(name + (" bind")).Position(position.x, position.y + currentY).Font(("Tahoma"), 11).Medium(vars::Tabs, (int)tab).SpawnIn(vars::Container, false);
				currentY += 25;
			}
		}

		inline void label(std::string name, Vector2 position, Tabs tab = Tabs::Visual, bool newline = true)
		{
			vars::labels[name] = std::make_shared<FGUI::CLabel>();
			ptrnBuilder.Widget(vars::labels[name]).Title(name).Position(position.x, position.y + currentY).Font(("Tahoma"), 11).Medium(vars::Tabs, (int)tab).SpawnIn(vars::Container, false);
			if (newline)
				currentY += 20;
		}

		inline void color_picker(std::string name, Vector2 position, Tabs tab = Tabs::Visual)
		{
			vars::colorPickers[name] = std::make_shared<FGUI::CColorPicker>();
			ptrnBuilder.Widget(vars::colorPickers[name]).Title(name).Position(position.x, currentY + position.y).Font(("Tahoma"), 11).Medium(vars::Tabs, (int)tab).SpawnIn(vars::Container, false);
			currentY += 20;
		}

		inline void textbox(std::string name, Vector2 position, Tabs tab = Tabs::Visual, std::string value = "")
		{
			vars::textBoxes[name] = std::make_shared<FGUI::CTextBox>();
			ptrnBuilder.Widget(vars::textBoxes[name]).Title(name).Position(position.x, position.y + currentY).Font(("Tahoma"), 11).Text(value).Medium(vars::Tabs, (int)tab).SpawnIn(vars::Container, false);
			currentY += 25;
		}

		inline void combobox(std::string name, std::vector<std::string> options, Vector2 position, Tabs tab = Tabs::Visual)
		{
			vars::comboBoxes[name] = std::make_shared<FGUI::CComboBox>();
			auto widget = ptrnBuilder.Widget(vars::comboBoxes[name]).Title(name).Position(position.x, currentY + position.y).Font(("Tahoma"), 11).Medium(vars::Tabs, (int)tab);

			for (auto &opt : options)
				widget.Entry(opt);

			widget.SpawnIn(vars::Container, false);
			currentY += 25;
		}

		inline void keybind(std::string name, Vector2 position, Tabs tab = Tabs::Visual)
		{
			vars::keybinders[name] = std::make_shared<FGUI::CKeyBinder>();
			ptrnBuilder.Widget(vars::keybinders[name]).Title(name).Position(position.x, position.y + currentY).Font(("Tahoma"), 11).Medium(vars::Tabs, (int)tab).SpawnIn(vars::Container, false);
			currentY += 25;
		}

		inline void slider(std::string name, Vector2 position, float value, float min, float max, Tabs tab = Tabs::Combat)
		{
			currentY += 10;
			vars::sliders[name] = std::make_shared<FGUI::CSlider>();
			ptrnBuilder.Widget(vars::sliders[name]).Title(name).Range(min, max).Value(value).Position(position.x, position.y + currentY).Font(("Tahoma"), 11).Medium(vars::Tabs, (int)tab).SpawnIn(vars::Container, false);
			currentY += 20;
		}

		inline void tabs(std::vector<std::string> tabs)
		{
			auto builder = ptrnBuilder.Widget(vars::Tabs).Position(0, 0).Font(("Tahoma"), 11, true, 1);
			for (auto &tab : tabs)
				builder.Tab(tab);

			builder.SpawnIn(vars::Container, false);
		}
	}

	inline void OnSetupDevice()
	{
		init = true;

		vars::checkBoxes = {};
		vars::buttons = {};
		vars::sliders = {};
		vars::comboBoxes = {};
		vars::colorPickers = {};
		vars::groupBoxes = {};
		vars::keybinders = {};

		vars::Container = std::make_shared<FGUI::CContainer>();
		vars::Tabs = std::make_shared<FGUI::CTabPanel>();
		wrapper::create_window(("Senko fun"), Vector2(200, 200), Vector2(350, 250), VK_INSERT); 
		wrapper::tabs({ ("Aimbot"), ("Visuals"), ("Misc")});

		// == Visuals == \\

		wrapper::checkbox("players", Vector2(0, 0), Tabs::Visual);
		wrapper::checkbox("box", {0,0}, Tabs::Visual, false, true);
		wrapper::combobox("box type", { "default", "corner" }, {}, Tabs::Visual);
		wrapper::checkbox("name", Vector2(0, 0), Tabs::Visual, false, true);
		wrapper::checkbox("distance", Vector2(0, 0), Tabs::Visual, false, true);
		wrapper::checkbox("skeleton", Vector2(0, 0), Tabs::Visual, false, true);
		wrapper::checkbox("weapon", Vector2(0, 0), Tabs::Visual, false, true);
		wrapper::slider("max distance", {}, 350.f, 50.f, 350.f, Tabs::Visual);

		wrapper::reset_height();
		wrapper::label("Loot", { 200, 0 }, Tabs::Visual);
		wrapper::checkbox("containers", { 200, 0 }, Tabs::Visual, false, true);
		wrapper::checkbox("dropped", { 200, 0 }, Tabs::Visual, false, true);
		wrapper::slider("item distance", { 200, 0 }, 50.f, 25.f, 300.f, Tabs::Visual);

		wrapper::reset_height();

		// == Combat == \\

		wrapper::checkbox("aimbot", {0,0}, Tabs::Combat);
		wrapper::slider("aimbot fov", {0,0}, 30.f, 10.f, 300.f, Tabs::Combat);
		wrapper::keybind("aimbot key", {0,0}, Tabs::Combat);
		wrapper::combobox("aim bone", {"head", "neck", "chest", "pelvis"}, {0,0}, Tabs::Combat);
		wrapper::checkbox("draw fov", {}, Tabs::Combat, false, true);
		//wrapper::currentY += 10;

		//wrapper::slider(("recoil %"), Vector2(0, 0.0f), 100.0f, 0.0f, 100.0f, Tabs::Combat);
		//wrapper::slider(("spread %"), Vector2(0, 0), 100.0f, 0.0f, 100.0f, Tabs::Combat);
		//wrapper::currentY -= 10;
		//wrapper::checkbox(("no sway"), Vector2(0, 0), Tabs::Combat);
		//wrapper::checkbox(("big bullets"), Vector2(0, 0), Tabs::Combat);
		//wrapper::checkbox(("fast bullets"), Vector2(0, 0), Tabs::Combat);
		//wrapper::checkbox(("insta eoka"), Vector2(0, 0), Tabs::Combat);
		//wrapper::checkbox(("automatic"), Vector2(0, 0), Tabs::Combat);
		//wrapper::checkbox(("draw targeting fov"), Vector2(0.0f, 0.0f), Tabs::Combat);
		//wrapper::reset_height();
		//wrapper::checkbox(("psilent"), Vector2(140.0f, 0), Tabs::Combat);
		//wrapper::checkbox(("always heli weakspot"), Vector2(140.0f, 0), Tabs::Combat);
		//wrapper::combobox(("hitbox override"), { ("none"), ("body"), ("head"), ("random (all)"), ("random (main)") }, Vector2(140.0f, 0), Tabs::Combat);
		//wrapper::checkbox(("manipulator"), Vector2(140.0f, 0), Tabs::Combat, true, false);
		//wrapper::checkbox(("autoshoot"), Vector2(140.0f, 0), Tabs::Combat);
		//wrapper::checkbox(("pierce"), Vector2(140.0f, 0), Tabs::Combat);
		//wrapper::slider(("targeting fov"), Vector2(140.0f, 10.0f), 300.0f, 30.0f, 300.0f, Tabs::Combat);

		wrapper::reset_height();

		// == Misc == \\

		//wrapper::label("Weapon", {}, Tabs::Misc);
		wrapper::checkbox("adjust stamina", {}, Tabs::Misc);

		//wrapper::currentY += 10;
		//wrapper::slider(("camera fov"), Vector2(0, 0.0f), 90.0f, 30.0f, 160.0f, Tabs::Misc);
		//wrapper::currentY -= 15;
		//wrapper::keybind(("zoom bind"), Vector2(0, 0.0f), Tabs::Misc);
		//wrapper::currentY += 5;
		//wrapper::checkbox(("fake shots"), Vector2(0, 0), Tabs::Misc, true, false);
		//wrapper::combobox(("lightning"), { ("default"), ("dark"), ("light") }, Vector2(0, 0), Tabs::Misc);
		//wrapper::reset_height();
		//wrapper::checkbox(("no jumping restriction"), Vector2(160.0f, 0), Tabs::Misc);
		//wrapper::checkbox(("no attack restriction"), Vector2(160.0f, 0), Tabs::Misc);
		//wrapper::checkbox(("no sprinting restriction"), Vector2(160.0f, 0), Tabs::Misc);
		//wrapper::checkbox(("spider"), Vector2(160.0f, 0), Tabs::Misc);
		//wrapper::combobox(("crosshair"), { ("none"), ("plusminus"), ("evilcheats"), ("circle") }, Vector2(160.0f, 0), Tabs::Misc);
		//
		//wrapper::textbox(("config name"), Vector2(410.0f, 0), Tabs::Misc, ("default"));
/*		wrapper::button(("Save Config"), [&]() {
			if (!get_text(("config name")).empty())
				vars::Container->SaveToFile(settings::data_dir + ("\\") + get_text(("config name")) + (".cfg"));
		}, Vector2(455.0f, 0), Tabs::Misc);*/
		//wrapper::button(("Load Config"), [&]() {
		//	if (!get_text(("config name")).empty())
		//		vars::Container->LoadFromFile(settings::data_dir + ("\\") + get_text(("config name")) + (".cfg"));
		//}, Vector2(455.0f, 0), Tabs::Misc);

		//wrapper::button(("Panic"), [&]() {
		//	settings::panic = true;
		//}, Vector2(455.0f, 0), Tabs::Misc);

		//wrapper::reset_height();

		// == Colors == \\

		//wrapper::label(("players"), Vector2(0, 0), Tabs::Colors);
		//wrapper::label(("visible"), Vector2(20, 0), Tabs::Colors, false);
		//wrapper::color_picker(("visible players"), Vector2(0, 0), Tabs::Colors);
		//wrapper::label(("invisible"), Vector2(20, 0), Tabs::Colors, false);
		//wrapper::color_picker(("invisible players"), Vector2(0, 0), Tabs::Colors);
		//wrapper::currentY += 5;

		//wrapper::label(("sleepers"), Vector2(0, 0), Tabs::Colors);
		//wrapper::label(("visible"), Vector2(20, 0), Tabs::Colors, false);
		//wrapper::color_picker(("visible sleepers"), Vector2(0, 0), Tabs::Colors);
		//wrapper::label(("invisible"), Vector2(20, 0), Tabs::Colors, false);
		//wrapper::color_picker(("invisible sleepers"), Vector2(0, 0), Tabs::Colors);
		//wrapper::label(("visible skeleton"), Vector2(20, 0), Tabs::Colors, false);
		//wrapper::color_picker(("visible skeleton"), Vector2(0, 0), Tabs::Colors);
		//wrapper::label(("invisible skeleton"), Vector2(20, 0), Tabs::Colors, false);
		//wrapper::color_picker(("invisible skeleton"), Vector2(0, 0), Tabs::Colors);
		//wrapper::label(("vehicles"), Vector2(20, 0), Tabs::Colors, false);
		//wrapper::color_picker(("vehicles color"), Vector2(20, 0), Tabs::Colors); // -20 pixels
	}
}
