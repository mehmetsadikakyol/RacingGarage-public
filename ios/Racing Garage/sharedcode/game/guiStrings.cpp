
#include "guiStrings.h"


#define MAX_LANGS 2
typedef std::vector<std::string> stringList;

stringList gLangs;

stringList gGuiStringSet[MAX_LANGS];

int gCurrentLang = 0;

void guiStrings::init()
{
	gLangs.push_back("EN");
	gLangs.push_back("TR");


	// EN
	gGuiStringSet[0].push_back("Quick Race");	//0
	gGuiStringSet[0].push_back("Settings");
	gGuiStringSet[0].push_back("Garage");
	gGuiStringSet[0].push_back("High Scores");
	gGuiStringSet[0].push_back("Play");
	gGuiStringSet[0].push_back("Color");
	gGuiStringSet[0].push_back("L .Plate");
	gGuiStringSet[0].push_back("Driving");
	gGuiStringSet[0].push_back("Driver Name");
	gGuiStringSet[0].push_back("Country");
	gGuiStringSet[0].push_back("Sound");		//10
	gGuiStringSet[0].push_back("Graphics");
	gGuiStringSet[0].push_back("Language");
	gGuiStringSet[0].push_back("On");
	gGuiStringSet[0].push_back("Off");
	gGuiStringSet[0].push_back("High");
	gGuiStringSet[0].push_back("Low");
	gGuiStringSet[0].push_back("(restart required)");
	gGuiStringSet[0].push_back("Get Coins");
	gGuiStringSet[0].push_back("Top Speed");
	gGuiStringSet[0].push_back("Acceleration"); //20
	gGuiStringSet[0].push_back("Handling");
	gGuiStringSet[0].push_back("Nitro");
	gGuiStringSet[0].push_back("Upgrade");
	gGuiStringSet[0].push_back("Next  >>");
	gGuiStringSet[0].push_back("Resume");
	gGuiStringSet[0].push_back("Quit");
	gGuiStringSet[0].push_back("Ok");
	gGuiStringSet[0].push_back("Success");
	gGuiStringSet[0].push_back("(Use gem to increase your luck)");
	gGuiStringSet[0].push_back("Upgrade Operation Completed");//30
	gGuiStringSet[0].push_back("Success Rate:");
	gGuiStringSet[0].push_back("Perfect Upgrade");
	gGuiStringSet[0].push_back("Ultimate Upgrade");
	gGuiStringSet[0].push_back("WRECK");
	gGuiStringSet[0].push_back("NEAR MISS");
	gGuiStringSet[0].push_back("PERFECT RUN");
	gGuiStringSet[0].push_back("Near Miss :");
	gGuiStringSet[0].push_back("Perfect Run :");
	gGuiStringSet[0].push_back("Placement :");
	gGuiStringSet[0].push_back("Drift :"); //40
	gGuiStringSet[0].push_back("Reverse Lane :");
	gGuiStringSet[0].push_back("Gems Collected :");
	gGuiStringSet[0].push_back("Career");
	gGuiStringSet[0].push_back("Custom");
	gGuiStringSet[0].push_back("Online");
	gGuiStringSet[0].push_back("Start");
	gGuiStringSet[0].push_back("Stage ");
	gGuiStringSet[0].push_back("Seconds");
	gGuiStringSet[0].push_back("Level");
	gGuiStringSet[0].push_back("Sell"); //50
	gGuiStringSet[0].push_back("Cancel");
	gGuiStringSet[0].push_back("Are you sure?");
	gGuiStringSet[0].push_back("Sell price is : ");
	gGuiStringSet[0].push_back("Most Expensive Cars");
	gGuiStringSet[0].push_back("Best Endless Race");
	gGuiStringSet[0].push_back("Online Medals");
	gGuiStringSet[0].push_back("Longest Drive");
	gGuiStringSet[0].push_back("Your Score : ");
	gGuiStringSet[0].push_back("Rank");
	gGuiStringSet[0].push_back("Name"); //60
	gGuiStringSet[0].push_back("Car");
	gGuiStringSet[0].push_back("Score");
	gGuiStringSet[0].push_back("Search");
	gGuiStringSet[0].push_back("Press search button to find opponent.");
	gGuiStringSet[0].push_back("Searching for opponent...");
	gGuiStringSet[0].push_back("Unable to connect server. Please try again later.");
	gGuiStringSet[0].push_back("Unable to find opponent. Please try again later.");
	gGuiStringSet[0].push_back("Opponent found. Game will automatically start.");
	gGuiStringSet[0].push_back("Online Medals");
	gGuiStringSet[0].push_back("Waiting for opponent's time score."); //70
	gGuiStringSet[0].push_back("Race not completed.");
	gGuiStringSet[0].push_back("Draw. + 1 Online medal.");
	gGuiStringSet[0].push_back("You win. + 2 Online medals.");
	gGuiStringSet[0].push_back("You lose.");
	gGuiStringSet[0].push_back("Like Our Page");
	gGuiStringSet[0].push_back("Watch Video");
	gGuiStringSet[0].push_back("Purchase");
	gGuiStringSet[0].push_back("Free");
	gGuiStringSet[0].push_back("Tap screen to open nitro!");
	gGuiStringSet[0].push_back("Restart"); //80
	gGuiStringSet[0].push_back("Steering");
	gGuiStringSet[0].push_back("Tilt");
	gGuiStringSet[0].push_back("Touch");
	gGuiStringSet[0].push_back("Sensitivity");
	gGuiStringSet[0].push_back("Manual");
	gGuiStringSet[0].push_back("Auto");
	gGuiStringSet[0].push_back("Rate us");
	gGuiStringSet[0].push_back("Lamp");
	gGuiStringSet[0].push_back("Amateur");
	gGuiStringSet[0].push_back("Medium");//90
	gGuiStringSet[0].push_back("Elite");
	gGuiStringSet[0].push_back("Professional");
	gGuiStringSet[0].push_back("Beyond");
	gGuiStringSet[0].push_back("Tutorial");
	gGuiStringSet[0].push_back("Classic");
	gGuiStringSet[0].push_back("Duel");
	gGuiStringSet[0].push_back("Elimination");
	gGuiStringSet[0].push_back("Knockdown");
	gGuiStringSet[0].push_back("Reverse");
	gGuiStringSet[0].push_back("Drift : "); //100
	gGuiStringSet[0].push_back(" meters");
	gGuiStringSet[0].push_back("Tutorial Completed :");
	gGuiStringSet[0].push_back("Tutorial Completed");
	gGuiStringSet[0].push_back("Tilt left to left steering !");
	gGuiStringSet[0].push_back("Tilt right to right steering !");
	gGuiStringSet[0].push_back("Press brake and tilt left to drift !");
	gGuiStringSet[0].push_back("Press nitro to accelerate fast !");
	gGuiStringSet[0].push_back("Chaos");
	gGuiStringSet[0].push_back("Against Time");
	gGuiStringSet[0].push_back("Finish Lap :"); //110
	gGuiStringSet[0].push_back("Golds Gained :");
	gGuiStringSet[0].push_back("Gems Gained :");
	gGuiStringSet[0].push_back(" Levels Completed");
	gGuiStringSet[0].push_back("All Levels Completed");
	gGuiStringSet[0].push_back("Auto Match");
	gGuiStringSet[0].push_back("Invite Friends");
	gGuiStringSet[0].push_back("Racers : ");
	gGuiStringSet[0].push_back(" Medal Reward");
	gGuiStringSet[0].push_back("Medals Gained :");
	gGuiStringSet[0].push_back("Can not start online race !"); //120
	gGuiStringSet[0].push_back("Please try again later.");
	gGuiStringSet[0].push_back(" wins the race !");
	gGuiStringSet[0].push_back("Exit from game?");
	gGuiStringSet[0].push_back("Install a free game?");
	gGuiStringSet[0].push_back("Yes");
	gGuiStringSet[0].push_back("No");
	gGuiStringSet[0].push_back("Day");
	gGuiStringSet[0].push_back("Night");
	gGuiStringSet[0].push_back("Normal");
	gGuiStringSet[0].push_back(". Day Bonus"); //130
	gGuiStringSet[0].push_back("Knock Out"); 
	gGuiStringSet[0].push_back("Knock Out :"); 
	
	



	// TR
	gGuiStringSet[1].push_back("Hýzlý Yarýþ");
	gGuiStringSet[1].push_back("Ayarlar");
	gGuiStringSet[1].push_back("Garaj");
	gGuiStringSet[1].push_back("Skorlar");
	gGuiStringSet[1].push_back("Oyna");
	gGuiStringSet[1].push_back("Renk");
	gGuiStringSet[1].push_back("Plaka");
	gGuiStringSet[1].push_back("Sürüþ");
	gGuiStringSet[1].push_back("Sürücü Adý");
	gGuiStringSet[1].push_back("Ülke");
	gGuiStringSet[1].push_back("Ses"); //10
	gGuiStringSet[1].push_back("Grafik");
	gGuiStringSet[1].push_back("Dil");
	gGuiStringSet[1].push_back("Açýk");
	gGuiStringSet[1].push_back("Kapalý");
	gGuiStringSet[1].push_back("Yüksek");
	gGuiStringSet[1].push_back("Düþük");
	gGuiStringSet[1].push_back("(tekrar baþlatma gerektirir)");
	gGuiStringSet[1].push_back("Para Al");
	gGuiStringSet[1].push_back("Üst Hýz");
	gGuiStringSet[1].push_back("Ývmelenme"); //20
	gGuiStringSet[1].push_back("Hakimiyet");
	gGuiStringSet[1].push_back("Nitro");
	gGuiStringSet[1].push_back("Yükselt");
	gGuiStringSet[1].push_back("Ýleri  >>");
	gGuiStringSet[1].push_back("Devam");
	gGuiStringSet[1].push_back("Çýkýþ");
	gGuiStringSet[1].push_back("Tamam");
	gGuiStringSet[1].push_back("Baþarýlý");
	gGuiStringSet[1].push_back("(Cevher kullanarak þansýnýzý artýrýn)");
	gGuiStringSet[1].push_back("Yükseltme Ýþlemi Tamamlandý");//30
	gGuiStringSet[1].push_back("Baþarý Oraný:");
	gGuiStringSet[1].push_back("Mükemmel Yükseltme");
	gGuiStringSet[1].push_back("En Üst Düzey Yükseltme");
	gGuiStringSet[1].push_back("ENKAZ");
	gGuiStringSet[1].push_back("KIL PAYI");
	gGuiStringSet[1].push_back("MÜKEMMEL SÜRÜÞ");
	gGuiStringSet[1].push_back("Kýl Payý :");
	gGuiStringSet[1].push_back("Mükemmel Sürüþ :");
	gGuiStringSet[1].push_back("Sýralama :");
	gGuiStringSet[1].push_back("Sürüklenme :"); //40
	gGuiStringSet[1].push_back("Ters Þerit :");
	gGuiStringSet[1].push_back("Toplanan Cevher :");
	gGuiStringSet[1].push_back("Kariyer");
	gGuiStringSet[1].push_back("Özel");
	gGuiStringSet[1].push_back("Online");
	gGuiStringSet[1].push_back("Baþla");
	gGuiStringSet[1].push_back("Etap ");
	gGuiStringSet[1].push_back("Saniye");
	gGuiStringSet[1].push_back("Seviye");
	gGuiStringSet[1].push_back("Sat");//50
	gGuiStringSet[1].push_back("Vazgeç");
	gGuiStringSet[1].push_back("Emin misiniz?");
	gGuiStringSet[1].push_back("Satýþ fiyatý : ");
	gGuiStringSet[1].push_back("En Pahalý Arabalar");
	gGuiStringSet[1].push_back("En Ýyi Sonsuz Yarýþ");
	gGuiStringSet[1].push_back("Online Madalyalar");
	gGuiStringSet[1].push_back("En Uzun Sürüþ");
	gGuiStringSet[1].push_back("Senin Skorun : ");
	gGuiStringSet[1].push_back("Sýra");
	gGuiStringSet[1].push_back("Ýsim"); //60
	gGuiStringSet[1].push_back("Araba");
	gGuiStringSet[1].push_back("Skor");
	gGuiStringSet[1].push_back("Ara");
	gGuiStringSet[1].push_back("Rakip bulmak için ara düðmesine basýn.");
	gGuiStringSet[1].push_back("Rakip aranýyor...");
	gGuiStringSet[1].push_back("Sunucuya baðlanýlamýyor. Lütfen daha sonra tekrar deneyin.");
	gGuiStringSet[1].push_back("Rakip bulunamadý. Lütfen daha sonra tekrar deneyin.");
	gGuiStringSet[1].push_back("Rakip bulundu. Oyun otomatik olarak baþlayacak.");
	gGuiStringSet[1].push_back("Online Madalya");
	gGuiStringSet[1].push_back("Rakibin zaman skoru bekleniyor."); //70
	gGuiStringSet[1].push_back("Yarýþ tamamlanmadý.");
	gGuiStringSet[1].push_back("Berabere. + 1 Online madalya.");
	gGuiStringSet[1].push_back("Kazandýn. + 2 Online madalya.");
	gGuiStringSet[1].push_back("Kaybettin.");
	gGuiStringSet[1].push_back("Sayfa Beðen");
	gGuiStringSet[1].push_back("Video Ýzle");
	gGuiStringSet[1].push_back("Satýn Al");
	gGuiStringSet[1].push_back("Bedava");
	gGuiStringSet[1].push_back("Nitro açmak için ekrana dokunun!");
	gGuiStringSet[1].push_back("Yeniden Baþla"); //80
	gGuiStringSet[1].push_back("Kontrol");
	gGuiStringSet[1].push_back("Ývme");
	gGuiStringSet[1].push_back("Tuþ");
	gGuiStringSet[1].push_back("Hassasiyet");
	gGuiStringSet[1].push_back("Manuel");
	gGuiStringSet[1].push_back("Oto");
	gGuiStringSet[1].push_back("Puan ver");
	gGuiStringSet[1].push_back("Lamba");
	gGuiStringSet[1].push_back("Amatör");
	gGuiStringSet[1].push_back("Orta");//90
	gGuiStringSet[1].push_back("Elit");
	gGuiStringSet[1].push_back("Profesyonel");
	gGuiStringSet[1].push_back("Ötesi");
	gGuiStringSet[1].push_back("Alýþtýrma");
	gGuiStringSet[1].push_back("Klasik");
	gGuiStringSet[1].push_back("Düello");
	gGuiStringSet[1].push_back("Eleme");
	gGuiStringSet[1].push_back("Saf Dýþý");
	gGuiStringSet[1].push_back("Ters");
	gGuiStringSet[1].push_back("Sürüklenme : "); //100
	gGuiStringSet[1].push_back(" metre");
	gGuiStringSet[1].push_back("Alýþtýrma Tamamlandý :");
	gGuiStringSet[1].push_back("Alýþtýrma Tamamlandý");
	gGuiStringSet[1].push_back("Sola dönmek için cihazý sola yatýrýn !");
	gGuiStringSet[1].push_back("Saða dönmek için cihazý saða yatýrýn !");
	gGuiStringSet[1].push_back("Cihazý sola yatýrýp ve frene basýn !");
	gGuiStringSet[1].push_back("Nitroya basýn ve daha fazla hýzlanýn !");
	gGuiStringSet[1].push_back("Kargaþa");
	gGuiStringSet[1].push_back("Zamana Karþý");
	gGuiStringSet[1].push_back("Tur tamamlanma :"); // 110
	gGuiStringSet[1].push_back("Altýn Ödülü :");
	gGuiStringSet[1].push_back("Mücevher Ödülü :");
	gGuiStringSet[1].push_back(" Aþamalarý Tamamlandý");
	gGuiStringSet[1].push_back("Bütün Aþamalar Tamamlandý");
	gGuiStringSet[1].push_back("Rastgele");
	gGuiStringSet[1].push_back("Davet Et");
	gGuiStringSet[1].push_back("Yarýþçýlar : ");
	gGuiStringSet[1].push_back(" Madalya Ödülü");
	gGuiStringSet[1].push_back("Kazanýlan Madalya :");
	gGuiStringSet[1].push_back("Online yarýþ baþlatýlamýyor !"); //120
	gGuiStringSet[1].push_back("Lütfen daha sonra tekrar deneyin.");
	gGuiStringSet[1].push_back(" yarýþý kazandý !");
	gGuiStringSet[1].push_back("Oyundan çýk?");
	gGuiStringSet[1].push_back("Ücretsiz bir oyun yükle?");
	gGuiStringSet[1].push_back("Evet");
	gGuiStringSet[1].push_back("Hayýr");
	gGuiStringSet[1].push_back("Gündüz");
	gGuiStringSet[1].push_back("Gece");
	gGuiStringSet[1].push_back("Normal");
	gGuiStringSet[1].push_back(". Gün Bonusu"); //130
	gGuiStringSet[1].push_back("Saf Dýþý"); 
	gGuiStringSet[1].push_back("Saf Dýþý :"); 
	
	
	


}

void guiStrings::setLang(std::string lang)
{
	int index = getLangIndex(lang);
	setLang(index);
}

std::string guiStrings::getLang()
{
	return gLangs[gCurrentLang];
}

std::string guiStrings::getString(int index)
{
	return gGuiStringSet[gCurrentLang][index];
}

void guiStrings::setLang(int index)
{
	gCurrentLang = index;
}

int guiStrings::getCurrentLang()
{
	return gCurrentLang;
}

int guiStrings::getLangIndex(std::string lang)
{
	for (int i = 0; i < gLangs.size(); i++)
	{
		if (gLangs[i].compare(lang) == 0)
			return i;
	}

	return 0;
}
