

#include <iostream>
#include<windows.h>
#include <string>

class ReelClip {
protected:
	std :: string author;
	int durationSec;
public:
	ReelClip(std::string author_, int durationSec_) :author(author_), durationSec(durationSec_) {
	}


	void publish() const {
		std::cout << "Author: " << author<<"Duration: " << durationSec << " seconds" << std::endl;
		std::cout << "File size: " << estimateFileSizeMb() << " MB" << std::endl;
		render();
		
	}

	virtual void render() const = 0;
	virtual double estimateFileSizeMb() const = 0;

	virtual ~ReelClip() {
		std::cout << "Видалення проєкту рілса автора:"<< author << std::endl;
	}


};

class MusicReel : public ReelClip {
private:
	std::string trackTitle;
	int bitrateKbps;
public:
	MusicReel(std::string author_, int durationSec_, std::string trackTitle_, int bitrateKbps_) : ReelClip(author_, durationSec_), trackTitle(trackTitle_), bitrateKbps(bitrateKbps_) {
	}

	double  estimateFileSizeMb() const override {
		return (bitrateKbps * durationSec) / 8192.0;
	}
	void render() const override {
		std::cout << "відтворення музичних роликів: " << trackTitle << std::endl;
		
	}
};

class FilteredReel : public ReelClip {
private:
	std::string* filters;
	int filterCount;
	int maxFilters;
public:
	FilteredReel(std::string author_, int durationSec_, int maxFilters_) : ReelClip(author_, durationSec_), maxFilters(maxFilters_), filterCount(0) {
		filters = new std::string[maxFilters];
		
	}

	bool addFilter(const std::string& filter) {
		if (filterCount < maxFilters) {
			filters[filterCount] = filter;
			filterCount++;
			return true;
		}
		return false;

	}
	~FilteredReel() override {
		delete[] filters;
		std::cout << "Видалення проєкту рілса автора:" << author << std::endl;
	}

	double estimateFileSizeMb() const override {
		return (durationSec * 1.5) + (filterCount * 2.5);;
	}

	void render() const override {
		for (int i = 0; i < filterCount; ++i) {
			std::cout << " - " << filters[i] << std::endl;
		}

		std::cout << "Рендеринг завершено!" << std::endl;
	
	}



};

int main()
{
    SetConsoleCP(1251);
	SetConsoleOutputCP(1251);  

	

	MusicReel* music = new MusicReel(
		"@tech_ua", 30, "Night Drive", 4500
	);

	FilteredReel* filtered = new FilteredReel(
		"@minotery", 20, 4
	);

	filtered->addFilter("Warm Cinema");
	filtered->addFilter("Slow Motion");
	filtered->addFilter("Auto Captions");

	const int FEED_SIZE = 2;
	ReelClip* feed[FEED_SIZE] = { music, filtered };

	for (int i = 0; i < FEED_SIZE; ++i) {
		feed[i]->publish();
		std::cout << std::endl;
	}

	for (int i = 0; i < FEED_SIZE; ++i) {
		delete feed[i];
	}

		
}
    


