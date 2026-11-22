#include "../../include/game/Game.h"
#include "../../include/game/Campaign.h"
#include "../../include/heap/Heap.h"
#include <SFML/Graphics.hpp>
#include <cmath>
#include <cstdlib>
#include <string>

using namespace sf;

void Game::LevelDescription(Renderer* c)
{
	RenderWindow window(VideoMode({ 1365, 765 }), "Level Description");

	Texture background;
	if (!background.loadFromFile("VaultHeist/assets/background/level-description.jpeg"))
		return;

	Sprite b(background);

	Texture btn;
	if (!btn.loadFromFile("VaultHeist/assets/background/level-description-buttons.png"))
		return;

	Sprite button[2] = { Sprite(btn), Sprite(btn) };
	for (int i = 0; i < 2; i++)
		button[i].setTextureRect(IntRect({ 90, 280 + (i * 460) }, { 718, 268 }));

	//rectangle boxes 
	
	RectangleShape box[3];
	for (int i = 0; i < 3; i++)
	{
		box[i].setSize(Vector2f(710, 70));
		box[i].setPosition(Vector2f(130, 310 + i*130));
		box[i].setFillColor(Color::Transparent);
	}

	//Description texts
	Font font;
	if (!font.openFromFile("VaultHeist/assets/fonts/lato/Lato-Italic.ttf"))
		return;

	Text s[3] = { Text(font),Text(font), Text(font) };
	for (int i = 0; i < 3; i++)
	{
		s[i].setString((i == 0) ? c->levelName : (i == 1) ? c->description : c->mission);
		FloatRect bounds = s[i].getLocalBounds();

		s[i].setOrigin(Vector2f(bounds.position.x + bounds.size.x / 2.0f, 0));

		s[i].setPosition(
			Vector2f(box[i].getPosition().x + box[i].getSize().x / 2.0f,
				box[i].getPosition().y + 10)
		);
	}

	while (window.isOpen())
	{
		Vector2i mousepos = Mouse::getPosition(window);

		while (const auto event = window.pollEvent())
		{
			if (event->is<Event::Closed>())
				window.close();

			if (const auto* mouse = event->getIf<Event::MouseButtonPressed>())
			{
				if (mouse->button == Mouse::Button::Left)
				{
					for (int i = 0; i < 2; i++)
						if (button[i].getGlobalBounds().contains(
							window.mapPixelToCoords(mousepos)))
						{
							if (i == 1)
							{
								window.close();
								Campaign camp;
								(c->actID == 1) ? camp.Act1() : (c->actID == 2) ? camp.Act2() : (c->actID == 3) ? camp.Act3() : camp.Act4();
							}
							else
							{
								//ayesha's level logic

								if (c->actID == 4)
								{
									window.close();
									LevelGenerator4(c);
								}
							}
						}
				}
			}
		}

		for (int i = 0; i < 2; i++)
		{
			if (button[i].getGlobalBounds().contains(
				window.mapPixelToCoords(mousepos)))
			{
				button[i].setScale(Vector2f(0.55, 0.55));
				button[i].setPosition(Vector2f(100 + (i * 400), 640));
			}
			else
			{
				button[i].setScale(Vector2f(0.5, 0.5));
				button[i].setPosition(Vector2f(110 + (i * 400), 640));
			}
		}

		window.clear(Color::Black);

		window.draw(b);
		window.draw(button[0]);
		window.draw(button[1]);
		for (int i = 0; i < 3; i++)
		{
			window.draw(s[i]);
			window.draw(box[i]);
		}

		window.display();
	}
}


//gameplay helper functions

 bool a4Fix(const MaxHeap& h, int& p, int& c) {   
	for (p = h.getSize() / 2 - 1; p >= 0; p--) {
		c = 2 * p + 1;
		if (c + 1 < h.getSize() && h.getElement(c + 1) > h.getElement(c)) c++;
		if (h.getElement(c) > h.getElement(p)) return true;
	}
	return false;
}

int a4Opt(const MaxHeap& s, int n, int mode) {  
	MaxHeap m(s);
	int k = 0, p, c;
	for (int hs = n; hs > 0; hs--) {
		while (a4Fix(m, p, c)) { m.swapElements(p, c); k++; }
		if (mode < 2 || hs < 2) break;
		m.swapElements(0, hs - 1); m.setSize(hs - 1); k++;
	}
	return k;
}

int a4Eval(const MaxHeap& h, int mode, int i, int j, string& why) {
	int hs = h.getSize(), lo = std::min(i, j), hi = std::max(i, j), sib = (hi % 2) ? hi + 1 : hi - 1;
	bool ex = mode >= 2 && hs >= 2 && lo == 0 && hi == hs - 1;
	if (ex && h.isMaxHeap()) return 2;
	if (hi < 1 || (hi - 1) / 2 != lo) why = ex ? "Fix the heap before extracting." : "Pick a parent and its child.";
	else if (h.getElement(hi) <= h.getElement(lo)) why = "Parent is already >= child.";
	else if (sib < hs && h.getElement(sib) > h.getElement(hi)) why = "Swap with the LARGER child.";
	else return 1;
	return 0;
}

 FloatRect a4R(float x, float y, float w, float h) { return FloatRect(Vector2f(x, y), Vector2f(w, h)); }

void a4T(RenderWindow& w, const Font& f, const string& s, unsigned int z, Vector2f p, Color c, bool mid = false) {
	Text t(f, s, z);
	t.setFillColor(c);
	if (mid) t.setOrigin(t.getLocalBounds().position + t.getLocalBounds().size / 2.0f);
	t.setPosition(p);
	w.draw(t);
}
 string a4Wrap(const string& s, size_t cols) {
	string out, line, word;
	for (size_t i = 0; i <= s.size(); i++) {
		if (i < s.size() && s[i] != ' ' && s[i] != '\n') { word += s[i]; continue; }
		if (!line.empty() && line.size() + word.size() + 1 > cols) { out += line + "\n"; line = word; }
		else line += (line.empty() ? "" : " ") + word;
		if (i < s.size() && s[i] == '\n') { out += line + "\n"; line = ""; }
		word = "";
	}
	return out + line;
}

void a4Box(RenderWindow& w, FloatRect r, Color fill, Color edge = Color::Transparent, float th = 0) {
	RectangleShape s(r.size);
	s.setPosition(r.position); s.setFillColor(fill); s.setOutlineColor(edge); s.setOutlineThickness(th);
	w.draw(s);
}
void a4Line(RenderWindow& w, Vector2f a, Vector2f b, float th, Color c) {
	RectangleShape r(Vector2f(sqrtf((b.x - a.x) * (b.x - a.x) + (b.y - a.y) * (b.y - a.y)), th));
	r.setOrigin(Vector2f(0, th / 2)); r.setPosition(a); r.setRotation(radians(atan2f(b.y - a.y, b.x - a.x))); r.setFillColor(c);
	w.draw(r);
}

void a4Star(RenderWindow& w, Vector2f c, Color fill, Color edge) {
	ConvexShape s(10);
	for (int i = 0; i < 10; i++) s.setPoint(i, c + Vector2f(cosf(i * 0.6283185f - 1.5707963f), sinf(i * 0.6283185f - 1.5707963f)) * ((i % 2) ? 11.0f : 24.0f));
	s.setFillColor(fill); s.setOutlineColor(edge); s.setOutlineThickness(2);
	w.draw(s);
}

void a4Btn(RenderWindow& w, const Font& f, FloatRect r, const string& l, bool en, bool hov) {
	a4Box(w, r, (en && hov) ? Color(70, 45, 110) : Color(28, 20, 50), en ? Color(255, 205, 70) : Color(90, 90, 90), 2);
	a4T(w, f, l, 14, r.position + r.size / 2.0f, en ? Color(235, 228, 210) : Color(110, 110, 110), true);
}

//main gameplay function

void Game::LevelGenerator4(Renderer* c) {

	//checking level mode/type
	int mode;
	if (c->mode == "Build")
		mode = 0;
	else if (c->mode == "Repair")
		mode = 1;
	else if (c->mode == "Extract")
		mode = 2;
	else if (c->mode == "Race")
		mode = 3;
	else
		mode = 4;

	//generating level heap
	srand(c->seed);
	int n = rand() % (15 - 6 + 1) + 6;
	int* arr = new int[n];
	for (int i = 0; i < n; i++)
		arr[i] = rand() % (99 - 10 + 1) + 10;

	MaxHeap heap(arr, n);
	int depth = heap.getDepth();
	if (mode == 2)
	{
		heap.buildMaxHeap();
		for (int i = 0; i < n; i++)
			arr[i] = heap.getElement(i);
	}

	RenderWindow window(VideoMode({ 1365, 765 }), c->levelName);

	//for proper animation
	window.setFramerateLimit(60);


	Texture background;
	if (!background.loadFromFile("VaultHeist/assets/background/gameplay.jpeg"))
		return;

	Sprite b(background);

	Font font;
	if (!font.openFromFile("VaultHeist/assets/fonts/lato/Lato-Italic.ttf"))
		return;

	//colors for trees
	const Color gold(255, 205, 70), red(235, 70, 70), grn(110, 225, 130), cyn(120, 220, 235), txt(235, 228, 210);
	//rectangles for positions
	const FloatRect pLvl = a4R(22, 22, 286, 173), pObj = a4R(22, 205, 286, 170), pScr = a4R(1120, 22, 237, 100), bar = a4R(1140, 264, 198, 40);
	const FloatRect pLog = a4R(22, 520, 358, 230), pIns = a4R(995, 520, 360, 230);
	//pause button: centre and radius (top of the screen, left of the score panel)
	const Vector2f pausePos(1085, 24);
	const float pauseR = 17;

	//text being displayed
	const string cbText[8] = { "Build Max Heap", "Heapify", "Extract Max", "Heap Sort", "Undo", "Replay", "Reset Level", "Hint" };
	const string goal[5] = { "Goal: every parent must be >= its children.", "Goal: restore the heap property (sift up and sift down).", "Goal: extract every maximum into the sorted region.",
							 "Goal: finish Heap Sort before the alarm fills.", "Goal: sort the array ascending to open the final vault." };

	//array boundary 
	const float cwd = min(44.0f, 570.0f / n), left = 688 - cwd * n / 2;
	FloatRect btn[8];
	for (int i = 0; i < 8; i++)
		btn[i] = a4R(440 + (i % 4) * 124, 668 + (i / 4) * 38, 118, 32);

	int steps = 0, pen = 0, cap = 0, optimal = 0, hIdx = 0, sel = -1, hA = -1, hB = -1, autoMode = 0, replayPos = 0, animI = -1, animJ = -1, fA = -1, fB = -1;
	int state = 0, stars = 0, fin = 0, exitA = 0;   // state: 0 playing, 1 won, 2 alarm full. exitA: 1 next level, 2 back
	bool hintUsed = false, autoUsed = false, autoEx = false, paused = false, replaying = false, animOn = false, resPend = false;
	float autoWait = 0, replayWait = 0, animT = 0, flashT = 0;
	string status, hintText;
	Color stCol = txt;
	DynArray<string> lg;   // event log
	DynArray<int> mv;      // move log: (i, j, type) triples. Undo and replay rebuild the state from it

	auto L = [&](const string& s) { lg.pushBack(s); };
	auto say = [&](const string& s, Color col) { status = s; stCol = col; };
	auto val = [&](int i) { return heap.getElement(i); };
	auto load = [&](const int* v, int s) {
		heap.setSize(n);
		for (int i = 0; i < n; i++)
			heap.setElement(i, v[i]);
		heap.setSize(s);   // sorted cells need full size
		};
	auto apply = [&](int i, int j, int t) {
		heap.swapElements(i, j);
		if (t == 2)
			heap.setSize(heap.getSize() == 2 ? 0 : heap.getSize() - 1);
		};
	auto rebuild = [&]() {
		load(arr, n);
		for (int k = 0; k + 2 < mv.size(); k += 3)
			apply(mv.get(k), mv.get(k + 1), mv.get(k + 2));
		};
	auto calc = [&](bool bonus) { return std::max(0, 1000 - 10 * (steps + pen) - 20 * pen + ((bonus && stars == 3) ? 100 : 0)); };
	auto reset = [&]() {
		//a4Gen(c->seed, mode, init, n); 
		load(arr, n);
		steps = pen = hIdx = autoMode = state = stars = fin = replayPos = 0; sel = hA = hB = -1; flashT = autoWait = 0; hintText = "";
		hintUsed = autoUsed = autoEx = paused = replaying = animOn = resPend = false;
		optimal = a4Opt(heap, n, mode);
		cap = (int)ceil((mode == 3 ? 1.2 : 1.5) * optimal) + 2;
		lg.clear(); mv.clear();
		L("HEAP_BUILD start (" + to_string(n) + " treasures)"); say("Click a treasure, then a second one to swap them.", txt);
		};
	auto check = [&]() {   // win / alarm-full test after every valid move or penalty
		int h0 = heap.getSize();
		heap.setSize(n);   // isSortedAscending only looks at the active region
		bool sorted = heap.isSortedAscending();
		heap.setSize(h0);
		if (mode <= 1 ? (h0 == n && heap.isMaxHeap()) : (h0 == 0 && sorted)) {
			state = 1;
			L(mode <= 1 ? "HEAPIFY_DONE heap restored" : "HEAP_SORT_COMPLETE");
		}
		else if (steps + pen >= cap) {
			state = 2;
			L("ALARM FULL - guards arrive");
		}
		if (state) {
			resPend = true;
			autoMode = 0;
		}
		};
	auto finish = [&]() {
		autoMode = 0; replaying = false; stars = 0;
		if (state == 1) {
			stars = (steps <= optimal && pen == 0) ? 3 : (steps <= 1.25 * optimal && pen <= 1) ? 2 : 1;
			if (hintUsed)
				stars = std::min(stars, 2);
			if (autoUsed)
				stars = 1;
			if (stars > c->stars) {
				c->updateStar(c, 4, stars);
				c->stars = stars;
			}
		}
		fin = calc(state == 1);
		if (state == 1) {
			//call your winning screen function here
			//stars earned are stored in stars
			//steps taken are stored in steps
			//penalties are stored in pen
			//alarm used are steps + pen
			// score is stored in fin
			cout << "won\n";
		}
		else {
			//call your losing screen function here
			cout << "lost\n";
		}
		};
	auto doMove = [&](int i, int j, int t) {
		int h0 = heap.getSize(), vi = val(i), vj = val(j);
		mv.pushBack(i); mv.pushBack(j); mv.pushBack(t);
		apply(i, j, t); steps++; animOn = true; animI = i; animJ = j; animT = 0; sel = hA = hB = -1;
		L("HEAP_SWAP " + to_string(i) + "(" + to_string(vi) + ") <-> " + to_string(j) + "(" + to_string(vj) + ")");
		if (t == 2) {
			L("EXTRACT_MAX " + to_string(val(h0 - 1)));
			L("HEAP_SIZE_CHANGE " + to_string(h0) + " -> " + to_string(h0 - 1));
			L("MARK_SORTED idx " + to_string(h0 - 1));
			if (h0 == 2)
				L("MARK_SORTED idx 0");
			say("Max extracted. Now sift the new root down.", grn);
		}
		else
			say("Good swap.", grn);
		check();
		};
	auto nextMv = [&](int& i, int& j, int& t) {
		if (a4Fix(heap, i, j)) {
			t = 1;
			return true;
		}
		if (mode >= 2 && heap.getSize() >= 2) {
			i = 0;
			j = heap.getSize() - 1;
			t = 2;
			return true;
		}
		return false;
		};
	auto undo = [&]() {
		for (int k = 0; k < 3; k++)
			mv.popBack();
		rebuild(); sel = hA = hB = -1; animOn = false; L("UNDO (alarm not refunded)"); say("Undone. The alarm does not go back down.", txt);
		};
	auto hint = [&]() {
		int hc = c->hints.size(), i, j, t;
		hintUsed = true; hintText = hc ? c->hints.get(hIdx++ % hc) : "Look for a parent that is smaller than a child.";
		if (mode != 4 && nextMv(i, j, t)) {
			hA = i;
			hB = j;
		}
		say(mode != 4 ? "Hint used (max 2 stars). Gold outline = next swap." : "Hint used (max 2 stars). No moves are shown on the boss level.", gold);
		L("HINT used");
		};
	auto startAuto = [&](int m) {   // 1 build/heapify, 2 one extraction, 3 full heap sort
		if (m == 1 && heap.isMaxHeap()) {
			say("The active heap is already valid.", txt);
			return;
		}
		if (m >= 2 && heap.getSize() < 2) {
			say("Nothing left to extract.", txt);
			return;
		}
		autoMode = m; autoEx = paused = false; autoUsed = true; autoWait = 0; sel = hA = hB = -1;
		L(m == 1 ? (heap.getSize() == n ? "HEAP_BUILD (auto)" : "HEAPIFY_START (auto)") : m == 2 ? "EXTRACT_MAX (auto)" : "HEAP_SORT (auto)");
		say("Auto-play running. This caps the level at 1 star.", gold);
		};
	auto replay = [&](bool on) {
		if (on && mv.size() < 3) {
			say("Nothing to replay yet.", txt);
			return;
		}
		if (on) {
			load(arr, n);
			replaying = true; replayPos = 0; replayWait = 0.3f; paused = animOn = false; autoMode = 0; sel = hA = hB = -1; L("REPLAY started");
		}
		else {
			rebuild();
			replaying = animOn = false;
			L("REPLAY finished");
			say("Replay finished.", txt);
		}
		};
	auto pick = [&](int idx) {   // player clicked treasure idx (tree node or array cell)
		int i = sel, t;
		string why;
		if (idx >= heap.getSize()) {
			say("That treasure is already in the sorted region.", txt);
			return;
		}
		if (sel < 0) {
			sel = idx;
			say("Selected index " + to_string(idx) + ". Click a second treasure.", txt);
			return;
		}
		sel = -1;
		if (i == idx) {
			say("Selection cleared.", txt);
			return;
		}
		t = a4Eval(heap, mode, i, idx, why);
		if (t) {
			doMove(i, idx, t);
			return;
		}
		pen++; fA = i; fB = idx; flashT = 0.6f; L("INVALID " + why); say("INVALID: " + why + " (+1 alarm)", red); check();
		};

	// layout: kind 0 = tree node, kind 1 = array cell
	auto slot = [&](int k, int i) {
		int lv = 0;
		while ((2 << lv) - 1 <= i)
			lv++;
		if (k)
			return Vector2f(left + (i + 0.5f) * cwd, 566);
		return Vector2f(335 + (i - ((1 << lv) - 1) + 0.5f) * 760 / (1 << lv), 75 + lv * (depth > 1 ? min(105.0f, 365.0f / (depth - 1)) : 0));
		};
	auto shown = [&](int k, int i) {   // position while the swap animation plays
		Vector2f p = slot(k, i), o = slot(k, i == animI ? animJ : animI);
		float e = animT * animT * (3 - 2 * animT);
		return (animOn && (i == animI || i == animJ)) ? o + (p - o) * e : p;
		};
	auto hit = [&](Vector2f m) {
		for (int i = 0; i < n; i++) {
			Vector2f p = slot(0, i), q = slot(1, i);
			if ((i < heap.getSize() && (m.x - p.x) * (m.x - p.x) + (m.y - p.y) * (m.y - p.y) <= 484) || (fabsf(m.x - q.x) <= cwd / 2 && fabsf(m.y - q.y) <= 19))
				return i;
		}
		return -1;
		};
	auto look = [&](int i, bool gh, Color& f, Color& e, float& th) {   // fill / outline / thickness shared by tree nodes and array cells
		bool bad = !gh && i > 0 && val(i) > val((i - 1) / 2);
		f = gh ? Color(85, 65, 25) : Color(25, 50, 85); e = gh ? gold : cyn; th = 2;
		if (bad) {
			e = red;
			th = 4;
		}
		if (i == hA || i == hB) {
			e = gold;
			th = 5;
		}
		if (i == sel) {
			f = Color(40, 110, 200);
			e = Color::White;
			th = 5;
		}
		if (flashT > 0 && (i == fA || i == fB)) {
			f = Color(150, 30, 30);
			e = red;
			th = 5;
		}
		return bad;
		};
	auto panel = [&](FloatRect r, const string& s, unsigned int z, Color col, float dy = 46) {
		a4T(window, font, a4Wrap(s, (size_t)((r.size.x - 28) / (z * 0.5f))), z, r.position + Vector2f(14, dy), col);
		};

	reset();
	Clock clk;
	while (window.isOpen()) {
		float dt = min(clk.restart().asSeconds(), 0.1f);
		Vector2f mp = window.mapPixelToCoords(Mouse::getPosition(window));
		int h0 = heap.getSize();
		bool busy = animOn || autoMode || replaying || state, canX = !busy && mode >= 2 && h0 >= 2, broken = !heap.isMaxHeap();
		bool en[8] = { !busy && h0 == n && broken, !busy && h0 > 1 && broken, canX, canX, !busy && mv.size() >= 3, (!animOn && !autoMode && !state && mv.size() >= 3) || replaying, state == 0, !busy };

		while (const optional<Event> ev = window.pollEvent()) {
			if (ev->is<Event::Closed>())
				window.close();
			if (const Event::KeyPressed* k = ev->getIf<Event::KeyPressed>()) {
				if (k->code == Keyboard::Key::Escape) {
					//add the pause menu function call here please
				}
				else if (k->code == Keyboard::Key::Space && (autoMode || replaying))
					paused = !paused;
				else if (k->code == Keyboard::Key::Z && en[4])
					undo();
				else if (k->code == Keyboard::Key::H && en[7])
					hint();
			}
			const Event::MouseButtonPressed* m = ev->getIf<Event::MouseButtonPressed>();
			if (!m || m->button != Mouse::Button::Left)
				continue;
			Vector2f p = window.mapPixelToCoords(m->position);

			//pause button clicked add the pause menu unction call here please 
			if ((p.x - pausePos.x) * (p.x - pausePos.x) + (p.y - pausePos.y) * (p.y - pausePos.y) <= pauseR * pauseR) {

				continue;
			}

			//checking which command button was pressed
			int bi = -1;
			for (int i = 0; i < 8; i++) {
				if (btn[i].contains(p))
					bi = i;
			}
			if (bi >= 0 && en[bi]) {
				if (bi < 4)
					startAuto((bi < 2) ? 1 : bi);
				else if (bi == 4)
					undo();
				else if (bi == 5)
					replay(!replaying);
				else if (bi == 6)
					reset();
				else
					hint();
			}
			else if (bi < 0 && !busy && hit(p) >= 0)
				pick(hit(p));
		}

		// ---- update
		flashT -= dt;
		if (animOn && (animT += dt / 0.4f) >= 1) {
			animT = 1;
			animOn = false;
		}
		if (!animOn && resPend) {
			resPend = false;
			finish();
		}
		if (!animOn && !replaying && autoMode && !paused && !state && (autoWait -= dt) <= 0) {
			int i, j, t;
			bool go = nextMv(i, j, t) && (t == 1 || (autoMode > 1 && !(autoMode == 2 && autoEx)));
			if (go && t == 2)
				autoEx = true;
			if (go) {
				doMove(i, j, t);
				autoWait = 0.2f;
			}
			else {
				autoMode = 0;
				L("AUTO complete");
				say("Auto-play finished.", txt);
			}
		}
		if (replaying && !animOn && !paused && (replayWait -= dt) <= 0) {
			if (replayPos * 3 < mv.size()) {
				int i = mv.get(replayPos * 3), j = mv.get(replayPos * 3 + 1);
				apply(i, j, mv.get(replayPos * 3 + 2));
				animOn = true; animI = i; animJ = j; animT = 0; replayPos++; replayWait = 0.3f;
			}
			else
				replay(false);
		}

		// ---- draw
		const int hs = heap.getSize();
		window.clear(Color::Black); window.draw(b);
		a4Box(window, a4R(328, 28, 774, 452), Color(8, 6, 20, 120));
		a4Box(window, a4R(392, 498, 596, 124), Color(8, 6, 20, 160));
		panel(pLvl, "Act 4 - The Heap Fortress\nLevel 4." + to_string(c->levelID) + ": " + c->levelName + "\nSteps: " + to_string(steps) + "   Penalties: " + to_string(pen) +
			"\nAlarm used: " + to_string(steps + pen) + " / " + to_string(cap) + "\nActive heap size: " + to_string(hs) + " / " + to_string(n), 14, txt);
		panel(pObj, c->mission + "\n\n" + goal[mode], 13, txt);
		a4T(window, font, "Score: " + to_string(calc(false)), 26, pScr.position + Vector2f(pScr.size.x / 2, 62), gold, true);
		a4T(window, font, "Best stars: " + to_string(c->stars) + " / 3", 13, pScr.position + Vector2f(pScr.size.x / 2, 90), txt, true);
		float rt = std::min(1.0f, (float)(steps + pen) / cap);
		a4Box(window, bar, Color(15, 12, 25, 220), gold, 2);
		a4Box(window, a4R(bar.position.x, bar.position.y, bar.size.x * rt, bar.size.y), rt < 0.5f ? Color(90, 200, 110) : rt < 0.8f ? Color(235, 195, 60) : red);
		a4T(window, font, to_string(steps + pen) + " / " + to_string(cap) + (rt >= 0.8f ? "  DANGER" : ""), 14, bar.position + Vector2f(bar.size.x / 2, bar.size.y + 12), txt, true);
		//event log, newest at the bottom
		for (int k = std::max(0, lg.size() - 8), y = 46; k < lg.size(); k++, y += 20)
			a4T(window, font, lg.get(k), 13, pLog.position + Vector2f(14, y), txt);
		panel(pIns, replaying ? "REPLAY " + to_string(replayPos) + " / " + to_string(mv.size() / 3) + (paused ? " (paused)" : "") : autoMode ? "AUTO-PLAY running - max 1 star" : status, 14, stCol);
		if (!hintText.empty())
			panel(pIns, "Hint: " + hintText, 13, gold, 110);
		a4T(window, font, "Click = select | Z undo | H hint | Space pause | Esc menu", 11, pIns.position + Vector2f(14, 208), Color(150, 145, 135));

		// tree: edges turn red when a child is larger than its parent; extracted nodes are only shown in the array
		for (int i = 1; i < hs; i++) {
			bool b = val(i) > val((i - 1) / 2);
			a4Line(window, slot(0, (i - 1) / 2), slot(0, i), b ? 4 : 3, b ? red : Color(170, 140, 80));
		}
		if (hs)
			a4T(window, font, "MAX (root)", 13, slot(0, 0) + Vector2f(0, -34), gold, true);
		for (int i = 0; i < n; i++) {
			if (i >= hs && !(animOn && i == animJ))
				continue;
			Color f, e; float th;
			bool bad = look(i, i >= hs, f, e, th);
			CircleShape ci(22);
			ci.setOrigin(Vector2f(22, 22)); ci.setPosition(shown(0, i)); ci.setFillColor(f); ci.setOutlineColor(e); ci.setOutlineThickness(th);
			window.draw(ci);
			a4T(window, font, to_string(val(i)), 16, shown(0, i), txt, true);
			if (bad)
				a4T(window, font, "!", 18, shown(0, i) + Vector2f(21, -21), red, true);
		}
		// array: labelled active / sorted regions, double border on sorted cells (not only colour)
		if (hs) {
			a4Line(window, Vector2f(left, 536), Vector2f(left + cwd * hs, 536), 2, cyn);
			a4T(window, font, "ACTIVE HEAP (size " + to_string(hs) + ")", 13, Vector2f(left + cwd * hs / 2, 524), cyn, true);
		}
		if (hs < n) {
			a4Line(window, Vector2f(left + cwd * hs, 536), Vector2f(left + cwd * n, 536), 2, gold);
			a4T(window, font, "SORTED", 13, Vector2f(left + cwd * (hs + n) / 2, 524), gold, true);
		}
		for (int i = 0; i < n; i++) {
			Color f, e; float th;
			bool bad = look(i, i >= hs, f, e, th);
			Vector2f p = shown(1, i);
			FloatRect r = a4R(p.x - cwd / 2 + 1.5f, p.y - 19, cwd - 3, 38);
			a4Box(window, r, f, e, th);
			if (i >= hs)
				a4Box(window, a4R(r.position.x + 4, r.position.y + 4, r.size.x - 8, r.size.y - 8), Color::Transparent, gold, 1);
			a4T(window, font, to_string(val(i)), 16, p, txt, true);
			if (bad)
				a4T(window, font, "!", 15, p + Vector2f(0, -26), red, true);
			a4T(window, font, to_string(i), 11, slot(1, i) + Vector2f(0, 29), Color(170, 165, 150), true);
		}
		for (int i = 0; i < 8; i++)
			a4Btn(window, font, btn[i], (i == 5 && replaying) ? "Stop Replay" : cbText[i], en[i], btn[i].contains(mp));

		// pause button: round, gold outline, two bars (brighter when the mouse is over it)
		bool pauseHover = (mp.x - pausePos.x) * (mp.x - pausePos.x) + (mp.y - pausePos.y) * (mp.y - pausePos.y) <= pauseR * pauseR;
		CircleShape pauseShape(pauseR);
		pauseShape.setOrigin(Vector2f(pauseR, pauseR));
		pauseShape.setPosition(pausePos);
		pauseShape.setFillColor(pauseHover ? Color(70, 45, 110) : Color(28, 20, 50));
		pauseShape.setOutlineColor(gold);
		pauseShape.setOutlineThickness(2);
		window.draw(pauseShape);
		a4Box(window, a4R(pausePos.x - 7, pausePos.y - 8, 5, 16), txt);
		a4Box(window, a4R(pausePos.x + 2, pausePos.y - 8, 5, 16), txt);

		window.display();
	}
}

//use this function and remove the function above if the winning and losing screens were not implemented

/*void Game::LevelGenerator4(Renderer* c) {

	//checking level mode/type
	int mode;
	if (c->mode == "Build")
		mode = 0;
	else if (c->mode == "Repair")
		mode = 1;
	else if (c->mode == "Extract")
		mode = 2;
	else if (c->mode == "Race")
		mode = 3;
	else
		mode = 4;

	//generating level heap
	srand(c->seed);
	int n = rand() % (15 - 6 + 1) + 6;
	int* arr = new int[n];
	for (int i = 0; i < n; i++)
		arr[i] = rand() % (99 - 10 + 1) + 10;

	MaxHeap heap(arr, n);
	int depth = heap.getDepth();
	if (mode == 2)
	{
		heap.buildMaxHeap();
		for (int i = 0; i < n; i++)
			arr[i] = heap.getElement(i);
	}

	RenderWindow window(VideoMode({ 1365, 765 }), c->levelName);

	//for proper animation
	window.setFramerateLimit(60);
	window.setView(View(a4R(0, 0, 1376, 768)));

	Texture background;
	if (!background.loadFromFile("VaultHeist/assets/background/gameplay.jpeg"))
		return;

	Sprite b(background);

	Font font;
	if (!font.openFromFile("VaultHeist/assets/fonts/lato/Lato-Italic.ttf"))
		return;

	//colors for trees
	const Color gold(255, 205, 70), red(235, 70, 70), grn(110, 225, 130), cyn(120, 220, 235), txt(235, 228, 210);
	//rectangles for positions
	const FloatRect pLvl = a4R(22, 22, 286, 173), pObj = a4R(22, 205, 286, 170), pScr = a4R(1120, 22, 237, 100), bar = a4R(1140, 264, 198, 40);
	const FloatRect pLog = a4R(22, 520, 358, 230), pIns = a4R(995, 520, 360, 230), rp = a4R(408, 170, 560, 420);
	//pause button: centre and radius (top of the screen, left of the score panel)
	const Vector2f pausePos(1085, 24);
	const float pauseR = 17;

	//text being displayed
	const string cbText[8] = { "Build Max Heap", "Heapify", "Extract Max", "Heap Sort", "Undo", "Replay", "Reset Level", "Hint" };
	const string goal[5] = { "Goal: every parent must be >= its children.", "Goal: restore the heap property (sift up and sift down).", "Goal: extract every maximum into the sorted region.",
							 "Goal: finish Heap Sort before the alarm fills.", "Goal: sort the array ascending to open the final vault." };

	//array boundary 
	const float cwd = min(44.0f, 570.0f / n), left = 688 - cwd * n / 2;
	FloatRect btn[8];
	for (int i = 0; i < 8; i++)
		btn[i] = a4R(440 + (i % 4) * 124, 668 + (i / 4) * 38, 118, 32);

	int steps = 0, pen = 0, cap = 0, optimal = 0, hIdx = 0, sel = -1, hA = -1, hB = -1, autoMode = 0, replayPos = 0, animI = -1, animJ = -1, fA = -1, fB = -1;
	int state = 0, stars = 0, fin = 0, exitA = 0, rc = 0, rid[3];   // state: 0 playing, 1 won, 2 alarm full. exitA: 1 next level, 2 back
	bool hintUsed = false, autoUsed = false, autoEx = false, paused = false, replaying = false, animOn = false, resPend = false, showRes = false;
	float autoWait = 0, replayWait = 0, animT = 0, flashT = 0;
	string status, hintText, rl[3];
	Color stCol = txt;
	DynArray<string> lg;   // event log
	DynArray<int> mv;      // move log: (i, j, type) triples. Undo and replay rebuild the state from it

	auto L = [&](const string& s) { lg.pushBack(s); };
	auto say = [&](const string& s, Color col) { status = s; stCol = col; };
	auto val = [&](int i) { return heap.getElement(i); };
	auto load = [&](const int* v, int s) {
		heap.setSize(n);
		for (int i = 0; i < n; i++)
			heap.setElement(i, v[i]);
		heap.setSize(s);   // sorted cells need full size
		};
	auto apply = [&](int i, int j, int t) {
		heap.swapElements(i, j);
		if (t == 2)
			heap.setSize(heap.getSize() == 2 ? 0 : heap.getSize() - 1);
		};
	auto rebuild = [&]() {
		load(arr, n);
		for (int k = 0; k + 2 < mv.size(); k += 3)
			apply(mv.get(k), mv.get(k + 1), mv.get(k + 2));
		};
	auto calc = [&](bool bonus) { return std::max(0, 1000 - 10 * (steps + pen) - 20 * pen + ((bonus && stars == 3) ? 100 : 0)); };
	auto reset = [&]() {		
		load(arr, n);
		steps = pen = hIdx = autoMode = state = stars = fin = replayPos = 0; sel = hA = hB = -1; flashT = autoWait = 0; hintText = "";
		hintUsed = autoUsed = autoEx = paused = replaying = animOn = resPend = showRes = false;
		optimal = a4Opt(heap, n, mode);
		cap = (int)ceil((mode == 3 ? 1.2 : 1.5) * optimal) + 2;
		lg.clear(); mv.clear();
		L("HEAP_BUILD start (" + to_string(n) + " treasures)"); say("Click a treasure, then a second one to swap them.", txt);
		};
	auto check = [&]() {   // win / alarm-full test after every valid move or penalty
		int h0 = heap.getSize();
		heap.setSize(n);   // isSortedAscending only looks at the active region
		bool sorted = heap.isSortedAscending();
		heap.setSize(h0);
		if (mode <= 1 ? (h0 == n && heap.isMaxHeap()) : (h0 == 0 && sorted)) {
			state = 1;
			L(mode <= 1 ? "HEAPIFY_DONE heap restored" : "HEAP_SORT_COMPLETE");
		}
		else if (steps + pen >= cap) {
			state = 2;
			L("ALARM FULL - guards arrive");
		}
		if (state) {
			resPend = true;
			autoMode = 0;
		}
		};
	auto finish = [&]() {
		autoMode = 0; replaying = false; stars = 0;
		if (state == 1) {
			stars = (steps <= optimal && pen == 0) ? 3 : (steps <= 1.25 * optimal && pen <= 1) ? 2 : 1;
			if (hintUsed)
				stars = std::min(stars, 2);
			if (autoUsed)
				stars = 1;
			if (stars > c->stars) {
				c->updateStar(c, 4, stars);
				c->stars = stars;
			}
		}
		rc = 0; rl[rc] = "Retry"; rid[rc++] = 0;
		if (state == 1 && c->nlevel != nullptr && c->nlevel->actID == 4) {
			rl[rc] = "Next Level";
			rid[rc++] = 1;
		}
		rl[rc] = "Back to Campaign"; rid[rc++] = 2;
		fin = calc(state == 1); showRes = true;
		};
	auto doMove = [&](int i, int j, int t) {
		int h0 = heap.getSize(), vi = val(i), vj = val(j);
		mv.pushBack(i); mv.pushBack(j); mv.pushBack(t);
		apply(i, j, t); steps++; animOn = true; animI = i; animJ = j; animT = 0; sel = hA = hB = -1;
		L("HEAP_SWAP " + to_string(i) + "(" + to_string(vi) + ") <-> " + to_string(j) + "(" + to_string(vj) + ")");
		if (t == 2) {
			L("EXTRACT_MAX " + to_string(val(h0 - 1)));
			L("HEAP_SIZE_CHANGE " + to_string(h0) + " -> " + to_string(h0 - 1));
			L("MARK_SORTED idx " + to_string(h0 - 1));
			if (h0 == 2)
				L("MARK_SORTED idx 0");
			say("Max extracted. Now sift the new root down.", grn);
		}
		else
			say("Good swap.", grn);
		check();
		};
	auto nextMv = [&](int& i, int& j, int& t) {
		if (a4Fix(heap, i, j)) {
			t = 1;
			return true;
		}
		if (mode >= 2 && heap.getSize() >= 2) {
			i = 0;
			j = heap.getSize() - 1;
			t = 2;
			return true;
		}
		return false;
		};
	auto undo = [&]() {
		for (int k = 0; k < 3; k++)
			mv.popBack();
		rebuild(); sel = hA = hB = -1; animOn = false; L("UNDO (alarm not refunded)"); say("Undone. The alarm does not go back down.", txt);
		};
	auto hint = [&]() {
		int hc = c->hints.size(), i, j, t;
		hintUsed = true; hintText = hc ? c->hints.get(hIdx++ % hc) : "Look for a parent that is smaller than a child.";
		if (mode != 4 && nextMv(i, j, t)) {
			hA = i;
			hB = j;
		}
		say(mode != 4 ? "Hint used (max 2 stars). Gold outline = next swap." : "Hint used (max 2 stars). No moves are shown on the boss level.", gold);
		L("HINT used");
		};
	auto startAuto = [&](int m) {   // 1 build/heapify, 2 one extraction, 3 full heap sort
		if (m == 1 && heap.isMaxHeap()) {
			say("The active heap is already valid.", txt);
			return;
		}
		if (m >= 2 && heap.getSize() < 2) {
			say("Nothing left to extract.", txt);
			return;
		}
		autoMode = m; autoEx = paused = false; autoUsed = true; autoWait = 0; sel = hA = hB = -1;
		L(m == 1 ? (heap.getSize() == n ? "HEAP_BUILD (auto)" : "HEAPIFY_START (auto)") : m == 2 ? "EXTRACT_MAX (auto)" : "HEAP_SORT (auto)");
		say("Auto-play running. This caps the level at 1 star.", gold);
		};
	auto replay = [&](bool on) {
		if (on && mv.size() < 3) {
			say("Nothing to replay yet.", txt);
			return;
		}
		if (on) {
			load(arr, n);
			replaying = true; replayPos = 0; replayWait = 0.3f; paused = animOn = false; autoMode = 0; sel = hA = hB = -1; L("REPLAY started");
		}
		else {
			rebuild();
			replaying = animOn = false;
			L("REPLAY finished");
			say("Replay finished.", txt);
		}
		};
	auto pick = [&](int idx) {   // player clicked treasure idx (tree node or array cell)
		int i = sel, t;
		string why;
		if (idx >= heap.getSize()) {
			say("That treasure is already in the sorted region.", txt);
			return;
		}
		if (sel < 0) {
			sel = idx;
			say("Selected index " + to_string(idx) + ". Click a second treasure.", txt);
			return;
		}
		sel = -1;
		if (i == idx) {
			say("Selection cleared.", txt);
			return;
		}
		t = a4Eval(heap, mode, i, idx, why);
		if (t) {
			doMove(i, idx, t);
			return;
		}
		pen++; fA = i; fB = idx; flashT = 0.6f; L("INVALID " + why); say("INVALID: " + why + " (+1 alarm)", red); check();
		};

	// layout: kind 0 = tree node, kind 1 = array cell
	auto slot = [&](int k, int i) {
		int lv = 0;
		while ((2 << lv) - 1 <= i)
			lv++;
		if (k)
			return Vector2f(left + (i + 0.5f) * cwd, 566);
		return Vector2f(335 + (i - ((1 << lv) - 1) + 0.5f) * 760 / (1 << lv), 75 + lv * (depth > 1 ? min(105.0f, 365.0f / (depth - 1)) : 0));
		};
	auto shown = [&](int k, int i) {   // position while the swap animation plays
		Vector2f p = slot(k, i), o = slot(k, i == animI ? animJ : animI);
		float e = animT * animT * (3 - 2 * animT);
		return (animOn && (i == animI || i == animJ)) ? o + (p - o) * e : p;
		};
	auto hit = [&](Vector2f m) {
		for (int i = 0; i < n; i++) {
			Vector2f p = slot(0, i), q = slot(1, i);
			if ((i < heap.getSize() && (m.x - p.x) * (m.x - p.x) + (m.y - p.y) * (m.y - p.y) <= 484) || (fabsf(m.x - q.x) <= cwd / 2 && fabsf(m.y - q.y) <= 19))
				return i;
		}
		return -1;
		};
	auto rrect = [&](int i) { return a4R(688 - (rc * 174 - 14) / 2.0f + i * 174, 528, 160, 42); };
	auto look = [&](int i, bool gh, Color& f, Color& e, float& th) {   // fill / outline / thickness shared by tree nodes and array cells
		bool bad = !gh && i > 0 && val(i) > val((i - 1) / 2);
		f = gh ? Color(85, 65, 25) : Color(25, 50, 85); e = gh ? gold : cyn; th = 2;
		if (bad) {
			e = red;
			th = 4;
		}
		if (i == hA || i == hB) {
			e = gold;
			th = 5;
		}
		if (i == sel) {
			f = Color(40, 110, 200);
			e = Color::White;
			th = 5;
		}
		if (flashT > 0 && (i == fA || i == fB)) {
			f = Color(150, 30, 30);
			e = red;
			th = 5;
		}
		return bad;
		};
	auto panel = [&](FloatRect r, const string& s, unsigned int z, Color col, float dy = 46) {
		a4T(window, font, a4Wrap(s, (size_t)((r.size.x - 28) / (z * 0.5f))), z, r.position + Vector2f(14, dy), col);
		};

	reset();
	Clock clk;
	while (window.isOpen()) {
		float dt = min(clk.restart().asSeconds(), 0.1f);
		Vector2f mp = window.mapPixelToCoords(Mouse::getPosition(window));
		int h0 = heap.getSize();
		bool busy = animOn || autoMode || replaying || state, canX = !busy && mode >= 2 && h0 >= 2, broken = !heap.isMaxHeap();
		bool en[8] = { !busy && h0 == n && broken, !busy && h0 > 1 && broken, canX, canX, !busy && mv.size() >= 3, (!animOn && !autoMode && !state && mv.size() >= 3) || replaying, state == 0, !busy };

		while (const optional<Event> ev = window.pollEvent()) {
			if (ev->is<Event::Closed>())
				window.close();
			if (const Event::KeyPressed* k = ev->getIf<Event::KeyPressed>()) {
				if (k->code == Keyboard::Key::Escape) {
					//add the pause menu function here please 
				}
				else if (k->code == Keyboard::Key::Space && (autoMode || replaying))
					paused = !paused;
				else if (k->code == Keyboard::Key::Z && en[4])
					undo();
				else if (k->code == Keyboard::Key::H && en[7])
					hint();
			}
			const Event::MouseButtonPressed* m = ev->getIf<Event::MouseButtonPressed>();
			if (!m || m->button != Mouse::Button::Left)
				continue;
			Vector2f p = window.mapPixelToCoords(m->position);

			//showing result 
			if (showRes) {
				for (int i = 0; i < rc; i++) {
					if (rrect(i).contains(p)) {
						if (rid[i] == 0)
							reset();
						else {
							exitA = rid[i];
							window.close();
						}
						break;
					}
				}
				continue;
			}

			//pause button clicked add the pause menu function here please
			if ((p.x - pausePos.x) * (p.x - pausePos.x) + (p.y - pausePos.y) * (p.y - pausePos.y) <= pauseR * pauseR) {
				cout << "pressed\n";
				continue;
			}

			//checking which command button was pressed
			int bi = -1;
			for (int i = 0; i < 8; i++) {
				if (btn[i].contains(p))
					bi = i;
			}
			if (bi >= 0 && en[bi]) {
				if (bi < 4)
					startAuto((bi < 2) ? 1 : bi);
				else if (bi == 4)
					undo();
				else if (bi == 5)
					replay(!replaying);
				else if (bi == 6)
					reset();
				else
					hint();
			}
			else if (bi < 0 && !busy && hit(p) >= 0)
				pick(hit(p));
		}

		// ---- update
		flashT -= dt;
		if (animOn && (animT += dt / 0.4f) >= 1) {
			animT = 1;
			animOn = false;
		}
		if (!animOn && resPend) {
			resPend = false;
			finish();
		}
		if (!animOn && !replaying && autoMode && !paused && !state && (autoWait -= dt) <= 0) {
			int i, j, t;
			bool go = nextMv(i, j, t) && (t == 1 || (autoMode > 1 && !(autoMode == 2 && autoEx)));
			if (go && t == 2)
				autoEx = true;
			if (go) {
				doMove(i, j, t);
				autoWait = 0.2f;
			}
			else {
				autoMode = 0;
				L("AUTO complete");
				say("Auto-play finished.", txt);
			}
		}
		if (replaying && !animOn && !paused && (replayWait -= dt) <= 0) {
			if (replayPos * 3 < mv.size()) {
				int i = mv.get(replayPos * 3), j = mv.get(replayPos * 3 + 1);
				apply(i, j, mv.get(replayPos * 3 + 2));
				animOn = true; animI = i; animJ = j; animT = 0; replayPos++; replayWait = 0.3f;
			}
			else
				replay(false);
		}

		// ---- draw
		const int hs = heap.getSize();
		window.clear(Color::Black); window.draw(b);
		a4Box(window, a4R(328, 28, 774, 452), Color(8, 6, 20, 120));
		a4Box(window, a4R(392, 498, 596, 124), Color(8, 6, 20, 160));
		panel(pLvl, "Act 4 - The Heap Fortress\nLevel 4." + to_string(c->levelID) + ": " + c->levelName + "\nSteps: " + to_string(steps) + "   Penalties: " + to_string(pen) +
			"\nAlarm used: " + to_string(steps + pen) + " / " + to_string(cap) + "\nActive heap size: " + to_string(hs) + " / " + to_string(n), 14, txt);
		panel(pObj, c->mission + "\n\n" + goal[mode], 13, txt);
		a4T(window, font, "Score: " + to_string(calc(false)), 26, pScr.position + Vector2f(pScr.size.x / 2, 62), gold, true);
		a4T(window, font, "Best stars: " + to_string(c->stars) + " / 3", 13, pScr.position + Vector2f(pScr.size.x / 2, 90), txt, true);
		float rt = std::min(1.0f, (float)(steps + pen) / cap);
		a4Box(window, bar, Color(15, 12, 25, 220), gold, 2);
		a4Box(window, a4R(bar.position.x, bar.position.y, bar.size.x * rt, bar.size.y), rt < 0.5f ? Color(90, 200, 110) : rt < 0.8f ? Color(235, 195, 60) : red);
		a4T(window, font, to_string(steps + pen) + " / " + to_string(cap) + (rt >= 0.8f ? "  DANGER" : ""), 14, bar.position + Vector2f(bar.size.x / 2, bar.size.y + 12), txt, true);
		//event log, newest at the bottom
		for (int k = std::max(0, lg.size() - 8), y = 46; k < lg.size(); k++, y += 20)
			a4T(window, font, lg.get(k), 13, pLog.position + Vector2f(14, y), txt);
		panel(pIns, replaying ? "REPLAY " + to_string(replayPos) + " / " + to_string(mv.size() / 3) + (paused ? " (paused)" : "") : autoMode ? "AUTO-PLAY running - max 1 star" : status, 14, stCol);
		if (!hintText.empty())
			panel(pIns, "Hint: " + hintText, 13, gold, 110);
		a4T(window, font, "Click = select | Z undo | H hint | Space pause | Esc menu", 11, pIns.position + Vector2f(14, 208), Color(150, 145, 135));

		// tree: edges turn red when a child is larger than its parent; extracted nodes are only shown in the array
		for (int i = 1; i < hs; i++) {
			bool b = val(i) > val((i - 1) / 2);
			a4Line(window, slot(0, (i - 1) / 2), slot(0, i), b ? 4 : 3, b ? red : Color(170, 140, 80));
		}
		if (hs)
			a4T(window, font, "MAX (root)", 13, slot(0, 0) + Vector2f(0, -34), gold, true);
		for (int i = 0; i < n; i++) {
			if (i >= hs && !(animOn && i == animJ))
				continue;
			Color f, e; float th;
			bool bad = look(i, i >= hs, f, e, th);
			CircleShape ci(22);
			ci.setOrigin(Vector2f(22, 22)); ci.setPosition(shown(0, i)); ci.setFillColor(f); ci.setOutlineColor(e); ci.setOutlineThickness(th);
			window.draw(ci);
			a4T(window, font, to_string(val(i)), 16, shown(0, i), txt, true);
			if (bad)
				a4T(window, font, "!", 18, shown(0, i) + Vector2f(21, -21), red, true);
		}
		// array: labelled active / sorted regions, double border on sorted cells (not only colour)
		if (hs) {
			a4Line(window, Vector2f(left, 536), Vector2f(left + cwd * hs, 536), 2, cyn);
			a4T(window, font, "ACTIVE HEAP (size " + to_string(hs) + ")", 13, Vector2f(left + cwd * hs / 2, 524), cyn, true);
		}
		if (hs < n) {
			a4Line(window, Vector2f(left + cwd * hs, 536), Vector2f(left + cwd * n, 536), 2, gold);
			a4T(window, font, "SORTED", 13, Vector2f(left + cwd * (hs + n) / 2, 524), gold, true);
		}
		for (int i = 0; i < n; i++) {
			Color f, e; float th;
			bool bad = look(i, i >= hs, f, e, th);
			Vector2f p = shown(1, i);
			FloatRect r = a4R(p.x - cwd / 2 + 1.5f, p.y - 19, cwd - 3, 38);
			a4Box(window, r, f, e, th);
			if (i >= hs)
				a4Box(window, a4R(r.position.x + 4, r.position.y + 4, r.size.x - 8, r.size.y - 8), Color::Transparent, gold, 1);
			a4T(window, font, to_string(val(i)), 16, p, txt, true);
			if (bad)
				a4T(window, font, "!", 15, p + Vector2f(0, -26), red, true);
			a4T(window, font, to_string(i), 11, slot(1, i) + Vector2f(0, 29), Color(170, 165, 150), true);
		}
		for (int i = 0; i < 8; i++)
			a4Btn(window, font, btn[i], (i == 5 && replaying) ? "Stop Replay" : cbText[i], en[i], btn[i].contains(mp));

		// pause button: round, gold outline, two bars (brighter when the mouse is over it)
		bool pauseHover = (mp.x - pausePos.x) * (mp.x - pausePos.x) + (mp.y - pausePos.y) * (mp.y - pausePos.y) <= pauseR * pauseR;
		CircleShape pauseShape(pauseR);
		pauseShape.setOrigin(Vector2f(pauseR, pauseR));
		pauseShape.setPosition(pausePos);
		pauseShape.setFillColor(pauseHover ? Color(70, 45, 110) : Color(28, 20, 50));
		pauseShape.setOutlineColor(gold);
		pauseShape.setOutlineThickness(2);
		window.draw(pauseShape);
		a4Box(window, a4R(pausePos.x - 7, pausePos.y - 8, 5, 16), txt);
		a4Box(window, a4R(pausePos.x + 2, pausePos.y - 8, 5, 16), txt);

		if (showRes) {   // result overlay
			a4Box(window, a4R(0, 0, 1376, 768), Color(0, 0, 0, 170));
			a4Box(window, rp, Color(20, 14, 40, 245), gold, 3);
			a4T(window, font, state == 1 ? "VAULT CRACKED!" : "ALARM TRIGGERED!", 30, Vector2f(688, 208), state == 1 ? grn : red, true);
			for (int s = 0; s < 3; s++)
				a4Star(window, Vector2f(688 + (s - 1) * 70, 262), s < stars ? gold : Color(40, 36, 55), s < stars ? Color(255, 240, 170) : Color(120, 115, 130));
			const string d[5] = { "Stars: " + to_string(stars) + " / 3", "Steps: " + to_string(steps) + "   (optimal: " + to_string(optimal) + ")", "Penalties: " + to_string(pen),
								  "Alarm used: " + to_string(steps + pen) + " / " + to_string(cap), "Score: " + to_string(fin) };
			for (int i = 0; i < 5; i++)
				a4T(window, font, d[i], i ? 17 : 16, Vector2f(688, i ? 302 + 24 * i : 300), txt, true);
			if (state == 1) {
				string sa = mode <= 1 ? "Final heap: " : "Sorted array: ";
				for (int i = 0; i < n; i++)
					sa += to_string(val(i)) + " ";
				a4T(window, font, a4Wrap(sa, 60), 14, Vector2f(688, 455), gold, true);
				if (mode == 4) {
					a4Box(window, a4R(538, 488, 300, 36), Color(60, 45, 10), gold, 3);
					a4T(window, font, "FINAL VAULT UNLOCKED", 18, Vector2f(688, 505), gold, true);
				}
			}
			for (int i = 0; i < rc; i++)
				a4Btn(window, font, rrect(i), rl[i], true, rrect(i).contains(mp));
		}
		window.display();
	}
	if (exitA == 2)
	{
		Campaign c;
		c.Act4();
	}
	else if (exitA == 1 && c->nlevel != nullptr)
		LevelDescription(c->nlevel);   // Next level
} */
