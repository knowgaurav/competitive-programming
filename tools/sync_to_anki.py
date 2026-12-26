"""Preview Anki cards by default; use --apply for non-destructive AnkiConnect writes."""

import sys
import hashlib
import json
import base64
import urllib.request
import urllib.error
from pathlib import Path

ANKI_URL = "http://127.0.0.1:8765"

def anki_invoke(action: str, **params):
    payload = json.dumps({"action": action, "version": 6, "params": params}).encode("utf-8")
    req = urllib.request.Request(ANKI_URL, data=payload, headers={"Content-Type": "application/json"})
    try:
        with urllib.request.urlopen(req) as resp:
            data = json.loads(resp.read().decode("utf-8"))
            if data.get("error"):
                raise RuntimeError(f"AnkiConnect Error [{action}]: {data['error']}")
            return data.get("result")
    except urllib.error.URLError as e:
        raise ConnectionError(
            "Could not connect to Anki! Please make sure Anki Desktop is OPEN "
            "and the AnkiConnect add-on (code: 2055492159) is enabled."
        ) from e

def check_connection():
    ver = anki_invoke("version")
    print(f"Connected to Anki Desktop (AnkiConnect API v{ver})")
    return ver

def store_media(local_path: Path, anki_filename: str):
    if not local_path.exists():
        print(f"Warning: Media file not found: {local_path}")
        return False
    with open(local_path, "rb") as f:
        b64_data = base64.b64encode(f.read()).decode("utf-8")
    anki_invoke("storeMediaFile", filename=anki_filename, data=b64_data)
    print(f"Synced media: {anki_filename}")
    return True

def create_deck(deck_name: str):
    anki_invoke("createDeck", deck=deck_name)
    print(f"Deck ready: {deck_name}")


# Human, conversational styling with high contrast and friendly readability
CARD_CSS = """
<style>
  .anki-card {
    background-color: #1a1f2c !important;
    color: #f1f5f9 !important;
    padding: 24px 26px !important;
    border-radius: 14px !important;
    border: 1px solid #334155 !important;
    box-shadow: 0 10px 25px rgba(0, 0, 0, 0.4) !important;
    max-width: 660px !important;
    margin: 12px auto !important;
    font-family: -apple-system, BlinkMacSystemFont, "Segoe UI", Roboto, "Helvetica Neue", sans-serif !important;
    line-height: 1.6 !important;
    text-align: left !important;
  }
  .role-pill {
    display: inline-block !important;
    padding: 3px 10px !important;
    border-radius: 6px !important;
    font-size: 11px !important;
    font-weight: 700 !important;
    letter-spacing: 0.6px !important;
    text-transform: uppercase !important;
    margin-bottom: 12px !important;
  }
  .pill-interviewer { background: #3b82f6 !important; color: #ffffff !important; }
  .pill-candidate { background: #10b981 !important; color: #ffffff !important; }
  .pill-trap { background: #ef4444 !important; color: #ffffff !important; }

  .speaker-prompt {
    font-size: 17px !important;
    font-weight: 600 !important;
    color: #ffffff !important;
    line-height: 1.5 !important;
    margin: 8px 0 14px 0 !important;
  }
  .dialogue-box {
    background: rgba(59, 130, 246, 0.1) !important;
    border-left: 4px solid #60a5fa !important;
    padding: 14px 16px !important;
    border-radius: 0 8px 8px 0 !important;
    margin: 14px 0 !important;
    font-size: 15px !important;
    color: #e2e8f0 !important;
  }
  .takeaway-list {
    margin: 12px 0 !important;
    padding-left: 20px !important;
    color: #e2e8f0 !important;
    font-size: 15px !important;
  }
  .takeaway-list li {
    margin-bottom: 10px !important;
  }
  .code-inline {
    background: #0f172a !important;
    color: #38bdf8 !important;
    padding: 2px 7px !important;
    border-radius: 4px !important;
    font-family: Consolas, monospace !important;
    font-size: 14px !important;
    border: 1px solid #334155 !important;
  }
  .punchline {
    background: rgba(16, 185, 129, 0.12) !important;
    border-left: 4px solid #34d399 !important;
    padding: 12px 14px !important;
    border-radius: 0 6px 6px 0 !important;
    color: #a7f3d0 !important;
    font-size: 15px !important;
    font-weight: 600 !important;
    margin: 14px 0 !important;
  }
  .img-frame {
    margin-top: 18px !important;
    background: #ffffff !important;
    padding: 12px !important;
    border-radius: 10px !important;
    border: 1px solid #475569 !important;
    text-align: center !important;
  }
  .img-frame img {
    max-width: 100% !important;
    height: auto !important;
    display: block !important;
    margin: 0 auto !important;
  }
</style>
"""

def build_cherry_pickup_notes(base_dir: Path):
    problem_dir = base_dir / "topics" / "dynamic-programming" / "state-space-reduction" / "cherry-pickup"
    assets_dir = problem_dir / "assets"

    deck_name = "BigTech_DSA::Dynamic_Programming::State_Space_Reduction"
    print(f"Target deck: {deck_name} (existing notes are preserved)")

    # 1. Sync SVG Assets
    svg_files = {
        "diagram1_core_mental_leap.svg": assets_dir / "diagram1_core_mental_leap.svg",
        "diagram2_dp_transitions.svg": assets_dir / "diagram2_dp_transitions.svg",
        "diagram3_why_greedy_fails.svg": assets_dir / "diagram3_why_greedy_fails.svg",
        "diagram4_wavefront_stepping.svg": assets_dir / "diagram4_wavefront_stepping.svg",
        "diagram5_interview_flashcard.svg": assets_dir / "diagram5_interview_flashcard.svg",
    }

    for anki_name, path in svg_files.items():
        if not path.is_file():
            raise FileNotFoundError(f"Required SVG missing: {path}")

    tags = [
        "bigtech_dsa",
        "topic::dynamic_programming",
        "pattern::state_space_reduction",
        "problem::cherry_pickup",
        "leetcode::741"
    ]

    notes = [
        # Card 1: Conversational Trap & Mental Shift
        {
            "deckName": deck_name,
            "modelName": "Basic",
            "fields": {
                "Front": f"""{CARD_CSS}
                <div class="anki-card">
                    <span class="role-pill pill-interviewer">🚗 Uber Mock Interview</span>
                    <div class="speaker-prompt">
                        "Imagine an Uber driver picking up morning commuters on the way downtown, then driving back in the evening picking up more riders.<br><br>
                        A candidate just told me: <i>'Let's find the best path forward, delete those riders, and run DP back.'</i><br><br>
                        Why is that candidate walking into a trap?"
                    </div>
                </div>
                """,
                "Back": f"""{CARD_CSS}
                <div class="anki-card">
                    <span class="role-pill pill-candidate">🧑‍💻 How to Answer Like a Pro</span>
                    <div class="dialogue-box">
                        <b>"Because being greedy hurts your future self!"</b><br>
                        If you hog 5 riders on the outbound trip, you might block your return car and get 0 on the way back (total = 5).<br>
                        A smarter route takes 4 riders out, but unlocks 4 more on the return (total = 8)! The two trips depend on each other.
                    </div>
                    <div class="punchline">
                        💡 The Mindset Shift: Never model it as a round trip!<br>
                        Picture TWO friends leaving the garage at the exact same second, walking together to downtown. Walking backward is identical to walking forward.
                    </div>
                    <div class="img-frame">
                        <img src="diagram1_core_mental_leap.svg" />
                    </div>
                </div>
                """
            },
            "tags": tags + ["type::conversation"]
        },

        # Card 2: Conversational 4D to 3D Space Compression (Cloze)
        {
            "deckName": deck_name,
            "modelName": "Cloze",
            "fields": {
                "Text": f"""{CARD_CSS}
                <div class="anki-card">
                    <span class="role-pill pill-interviewer">⏱️ The 5-Second Math Trick</span>
                    <div class="speaker-prompt">
                        "Tracking two friends on a grid takes 4 variables: (r₁, c₁, r₂, c₂). That's O(N⁴) memory — your code will crash from Out-of-Memory.<br><br>
                        How do we kill one variable without breaking a sweat?"
                    </div>
                    <div class="dialogue-box">
                        <b>"Just check their watches!"</b><br>
                        Both friends take exactly 1 step per second. So at second <i>k</i>, their Manhattan distances are identical:<br>
                        <span class="code-inline">r₁ + c₁ = </span> {{{{c1::<span class="code-inline">r₂ + c₂ = k</span>}}}}<br><br>
                        That means column 2 is already decided by math:<br>
                        <span class="code-inline">c₂ = </span> {{{{c2::<span class="code-inline">r₁ + c₁ - r₂</span>}}}}<br><br>
                        We toss <span class="code-inline">c₂</span> out the window! State drops from {{{{c3::<b style="color:#f87171;">4D O(N⁴)</b>}}}} to {{{{c3::<b style="color:#34d399;">3D O(N³)</b>}}}}.
                    </div>
                </div>
                """,
                "Back Extra": f"""{CARD_CSS}
                <div class="anki-card">
                    <div class="img-frame">
                        <img src="diagram4_wavefront_stepping.svg" />
                    </div>
                </div>
                """
            },
            "tags": tags + ["type::conversation"]
        },

        # Card 3: Conversational Bug Trap (-1 vs -10^9)
        {
            "deckName": deck_name,
            "modelName": "Basic",
            "fields": {
                "Front": f"""{CARD_CSS}
                <div class="anki-card">
                    <span class="role-pill pill-trap">⚠️ Common Interview Bug</span>
                    <div class="speaker-prompt">
                        "When someone hits a thorn wall (-1) or walks out of bounds, candidates instinctively write:<br>
                        <code style="color:#fca5a5;">if (blocked) return -1;</code><br><br>
                        Why does that cause a subtle, brutal bug in this problem?"
                    </div>
                </div>
                """,
                "Back": f"""{CARD_CSS}
                <div class="anki-card">
                    <span class="role-pill pill-candidate">🧑‍💻 The Sneaky Math Bug</span>
                    <div class="dialogue-box">
                        <b>"Because of simple addition!"</b><br>
                        Imagine your friend is on a cherry cell (<b>+1</b>) and steps right into a brick wall (returns <b>-1</b>):<br><br>
                        <center style="font-size:17px; font-weight:700; color:#ef4444;">
                            +1 (cherry) + (-1) (dead end) = 0 !
                        </center><br>
                        Your DP thinks: <i>"Hey, 0 cherries! That's a totally legal path!"</i> It cheerfully walks straight through obstacles.
                    </div>
                    <div class="punchline">
                        🛡️ Always return <b>-10⁹</b> so blocked paths stay heavily negative and max() refuses to pick them.
                    </div>
                </div>
                """
            },
            "tags": tags + ["type::conversation"]
        },

        # Card 4: Conversational Collision Rule
        {
            "deckName": deck_name,
            "modelName": "Basic",
            "fields": {
                "Front": f"""{CARD_CSS}
                <div class="anki-card">
                    <span class="role-pill pill-interviewer">🍒 The Collision Question</span>
                    <div class="speaker-prompt">
                        "What if both friends step onto the exact same grid tile at the exact same time?<br><br>
                        How do we know they collided, and how many cherries do we score?"
                    </div>
                </div>
                """,
                "Back": f"""{CARD_CSS}
                <div class="anki-card">
                    <span class="role-pill pill-candidate">🧑‍💻 Direct & Simple Answer</span>
                    <div class="dialogue-box">
                        <b>1. How to know:</b> Just check <span class="code-inline">r₁ == r₂</span>.<br>
                        Since <span class="code-inline">c₂ = r₁ + c₁ - r₂</span>, if their rows match, their columns are automatically identical!<br><br>
                        <b>2. The Scoring:</b><br>
                        • If on the <b>same tile</b>: Count it ONCE (<span class="code-inline">grid[r₁][c₁]</span>). Two people can't eat the same cherry!<br>
                        • If on <b>different tiles</b>: Add both (<span class="code-inline">grid[r₁][c₁] + grid[r₂][c₂]</span>).
                    </div>
                    <div class="img-frame">
                        <img src="diagram2_dp_transitions.svg" />
                    </div>
                </div>
                """
            },
            "tags": tags + ["type::conversation"]
        },

        # Card 5: Conversational Round 2 Curveball (10 agents)
        {
            "deckName": deck_name,
            "modelName": "Basic",
            "fields": {
                "Front": f"""{CARD_CSS}
                <div class="anki-card">
                    <span class="role-pill pill-interviewer">🚀 Google Round 2 Curveball</span>
                    <div class="speaker-prompt">
                        "Great job with 2 friends. Now say Google wants <b>10 autonomous drones</b> doing this at the same time.<br><br>
                        Can you just extend your DP state to (r₁, r₂, ..., r₁₀)?"
                    </div>
                </div>
                """,
                "Back": f"""{CARD_CSS}
                <div class="anki-card">
                    <span class="role-pill pill-candidate">🧑‍💻 The Big Tech Flex</span>
                    <div class="dialogue-box">
                        <b>"No way — DP blows up to O(N¹¹) and won't finish in our lifetime!"</b><br><br>
                        Instead, pivot to <b>Min-Cost Max-Flow (Network Flow)</b>:<br>
                        1. Split each cell into an entrance node and exit node.<br>
                        2. Put an edge between them with <b>capacity 1</b> and <b>negative cost</b> (to grab the cherry once).<br>
                        3. Add a bypass edge with <b>capacity 9</b> and <b>cost 0</b> (so other drones can fly through).<br>
                        4. Push 10 units of flow. It runs in fast polynomial time!
                    </div>
                    <div class="punchline">
                        ✨ Saying this out loud shows the interviewer you understand the boundary between DP and Graph Algorithms!
                    </div>
                </div>
                """
            },
            "tags": tags + ["type::conversation"]
        },

        # Card 6: 30-Second Elevator Pitch
        {
            "deckName": deck_name,
            "modelName": "Basic",
            "fields": {
                "Front": f"""{CARD_CSS}
                <div class="anki-card">
                    <span class="role-pill pill-interviewer">🎯 30-Second Interview Pitch</span>
                    <div class="speaker-prompt">
                        "Give me your game plan in 5 crisp sentences before you write a single line of code."
                    </div>
                </div>
                """,
                "Back": f"""{CARD_CSS}
                <div class="anki-card">
                    <span class="role-pill pill-candidate">🧑‍💻 Say These 5 Sentences Out Loud</span>
                    <ol class="takeaway-list">
                        <li><b>The Clone Trick:</b> <i>"I won't do a round trip — I'll send two synchronized friends forward from (0,0) together."</i></li>
                        <li><b>The Clock Lock:</b> <i>"Since both take 1 step per second, r₁ + c₁ = r₂ + c₂, so c₂ is derived. That cuts 4D DP to 3D O(N³)."</i></li>
                        <li><b>4 Joint Moves:</b> <i>"At each step, I explore Down-Down, Down-Right, Right-Down, Right-Right and take the max."</i></li>
                        <li><b>Collision Guard:</b> <i>"If r₁ == r₂, they share a square, so I only count the cherry once."</i></li>
                        <li><b>The -10⁹ Shield:</b> <i>"Dead ends return -10⁹ so invalid paths don't cancel out with cherries."</i></li>
                    </ol>
                    <div class="img-frame">
                        <img src="diagram5_interview_flashcard.svg" />
                    </div>
                </div>
                """
            },
            "tags": tags + ["type::conversation"]
        }
    ]

    print(f"\nPrepared {len(notes)} conversational cards for '{deck_name}'.")
    # Content-addressed filenames keep unrelated media and existing cards intact.
    media = {}
    for original, path in svg_files.items():
        digest = hashlib.sha256(path.read_bytes()).hexdigest()[:16]
        filename = f"cherry_pickup_{digest}_{original}"
        media[filename] = path
        for note in notes:
            for field in note["fields"]:
                note["fields"][field] = note["fields"][field].replace(original, filename)
    return deck_name, media, notes

def apply_sync(deck_name, svg_files, notes):
    check_connection()
    create_deck(deck_name)
    for anki_name, path in svg_files.items():
        if not anki_invoke("retrieveMediaFile", filename=anki_name):
            store_media(path, anki_name)
    print(f"\nChecking {len(notes)} cards for existing notes...")
    added = 0
    duplicate_or_skipped = 0

    for idx, note in enumerate(notes, 1):
        try:
            if not anki_invoke("canAddNotes", notes=[note])[0]:
                # Ask Anki to distinguish duplicates from missing models or fields.
                result = anki_invoke("canAddNotesWithErrorDetail", notes=[note])[0]
                reason = result.get("error") or "Note rejected by Anki"
                if "duplicate" in reason.lower():
                    duplicate_or_skipped += 1
                    continue
                raise RuntimeError(reason)
            note_id = anki_invoke("addNote", note=note)
            print(f"  [+] Card {idx} added (Note ID: {note_id})")
            added += 1
        except RuntimeError as e:
            if "duplicate" in str(e).lower():
                print(f"  [=] Card {idx} already exists (duplicate skipped)")
                duplicate_or_skipped += 1
            else:
                raise RuntimeError(f"Card {idx} could not be saved: {e}") from e

    print(f"\n[SUCCESS] Sync Complete: {added} cards added, {duplicate_or_skipped} existing cards preserved.")

if __name__ == "__main__":
    if sys.stdout.encoding != 'utf-8':
        try:
            sys.stdout.reconfigure(encoding='utf-8')
        except Exception:
            pass
    import argparse
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--apply", action="store_true", help="write cards and media to the local AnkiConnect instance")
    args = parser.parse_args()
    base_workspace = Path(__file__).resolve().parents[1]
    try:
        deck_name, svg_files, notes = build_cherry_pickup_notes(base_workspace)
        if args.apply:
            apply_sync(deck_name, svg_files, notes)
        else:
            print(f"DRY RUN: {len(notes)} cards, {len(svg_files)} SVGs; no Anki connection or writes were made.")
            print("Run with --apply to create the deck and add missing cards. Existing notes are never deleted.")
    except Exception as e:
        print(f"\n[ERROR] {e}")
        sys.exit(1)
