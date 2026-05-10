// kut.cpp: 定义应用程序的入口点。
//
#include <iostream>
#include "CLI/CLI11.hpp"
#include "rang.hpp"

using namespace std;
using namespace rang;

enum class Langs : int {
	C,
	CPP,
	Go,
	Python,
	GitTemplate
};

map<string, Langs> langmap = {
	{"c", Langs::C},
	{"cpp", Langs::CPP},
	{"go", Langs::Go},
	{"python", Langs::Python},
	{"git", Langs::GitTemplate}
};
map<Langs, string> langstrmap = {
	{Langs::C,"C"},
	{Langs::CPP,"C++"},
	{Langs::Go,"Go"},
	{Langs::Python,"Python"},
	{Langs::GitTemplate,"Git Template"}
};

void handleAddProject(Langs lang,string project_name){
	if (project_name == "") {
		cout << "Project name: ";
		cin >> project_name;
	}
	cout << fg::green << "Creating project " << project_name << "......Language " << langstrmap[lang] << fg::reset << endl;
}

int main(int argc,char** argv)
{
	CLI::App kut("Kut, a project management tool based on CPP", "Kut");
	kut.require_subcommand(1);
	auto* project = kut.add_subcommand("project", "Project subcommand");
	string proj_name = "";
	Langs lang = Langs::GitTemplate;
	project->add_option("-l", lang, "Project language or template")->transform(CLI::CheckedTransformer(langmap, CLI::ignore_case));
	project->add_option("-p", proj_name, "Project name");
	project->callback([&]() {
		handleAddProject(lang, proj_name);
		});
	CLI11_PARSE(kut, argc, argv);
	return 0;
}
