"""
Separate a song into stems using a locally downloaded AI model. The song can
either be a bare name kept in the main MixSpace folder, or a full path to an
audio file anywhere on disk.

Usage:
    venv/bin/python separate.py <name_or_path> --model <model_key>
    venv/bin/python separate.py <name_or_path> --full
    venv/bin/python separate.py --list-models

<name_or_path> is either the song's filename without extension (e.g.
"sample1" for sample1.wav, kept in the main MixSpace folder), or a full path
to an audio file anywhere on disk. Either way, the output folder is named
after the file's own base name.

--model runs a single model, writing into OutputStems/<name>/<model_key>/.

--full runs the full pipeline: separates the song into 6 stems, then further
splits the resulting drums stem into its parts (kick, snare, toms, hh, ride,
crash). Only leaf stems (the ones that were NOT split further) are kept, all
in one flat folder: OutputStems/<name>/.
"""
import argparse
import json
import os
import sys
from pathlib import Path

PROJECT_ROOT = Path(__file__).resolve().parent.parent

# Make sure the venv's bin dir (which holds the ffmpeg symlink) is on PATH,
# regardless of how this script was invoked.
VENV_BIN_DIR = str(Path(sys.executable).parent)
os.environ["PATH"] = VENV_BIN_DIR + os.pathsep + os.environ.get("PATH", "")
MODELS_DIR = PROJECT_ROOT / "Models"
OUTPUT_STEMS_DIR = PROJECT_ROOT / "OutputStems"
MODELS_MANIFEST = MODELS_DIR / "models.json"

SUPPORTED_EXTENSIONS = [".wav", ".mp3", ".flac", ".ogg", ".opus", ".m4a", ".aiff", ".ac3"]

# The --full pipeline: run this model on the song, then further split the
# stem named DRUM_SPLIT_SOURCE_STEM it produces using the drum-splitting model.
PRIMARY_MODEL_KEY = "htdemucs_6s"
DRUM_SPLIT_MODEL_KEY = "mdx_drum"
DRUM_SPLIT_SOURCE_STEM = "drums"


def load_models_manifest() -> dict:
    with open(MODELS_MANIFEST) as f:
        manifest = json.load(f)
    return {model["key"]: model for model in manifest["models"]}


def find_source_file(name: str) -> Path:
    for ext in SUPPORTED_EXTENSIONS:
        candidate = PROJECT_ROOT / f"{name}{ext}"
        if candidate.is_file():
            return candidate
    raise FileNotFoundError(
        f"No audio file named '{name}' (tried {', '.join(SUPPORTED_EXTENSIONS)}) in {PROJECT_ROOT}"
    )


def resolve_source(name_or_path: str) -> tuple[Path, str]:
    """Resolves the audio source file and the stem name used for the output
    folder. Accepts either a bare name (looked up in PROJECT_ROOT, as
    find_source_file always has) or a full path to an audio file anywhere
    on disk -- either way, the output folder is named after the file's own
    base name, never the full path.
    """
    as_path = Path(name_or_path)
    if as_path.is_absolute():
        if not as_path.is_file():
            raise FileNotFoundError(f"No such file: {as_path}")
        return as_path, as_path.stem
    return find_source_file(name_or_path), name_or_path


def run_model(source_file: Path, model_key: str, output_dir: Path) -> list[Path]:
    """Runs one model on one input file, writing clean-named stems into output_dir."""
    from audio_separator.separator import Separator

    models_by_key = load_models_manifest()
    if model_key not in models_by_key:
        available = ", ".join(models_by_key.keys())
        raise ValueError(f"Unknown model '{model_key}'. Available models: {available}")
    model = models_by_key[model_key]

    output_dir.mkdir(parents=True, exist_ok=True)

    separator = Separator(
        model_file_dir=str(MODELS_DIR),
        output_dir=str(output_dir),
        output_format="WAV",
    )
    separator.load_model(model_filename=model["modelFilename"])

    custom_output_names = {stem: stem for stem in model["stems"]}
    output_filenames = separator.separate(str(source_file), custom_output_names=custom_output_names)
    return [output_dir / filename for filename in output_filenames]


def separate_single_model(name: str, model_key: str) -> list[Path]:
    source_file, stem_name = resolve_source(name)
    output_dir = OUTPUT_STEMS_DIR / stem_name / model_key
    return run_model(source_file, model_key, output_dir)


def separate_full_pipeline(name: str) -> list[Path]:
    source_file, stem_name = resolve_source(name)
    output_dir = OUTPUT_STEMS_DIR / stem_name
    output_dir.mkdir(parents=True, exist_ok=True)

    print(f"[stage 1/2] Running '{PRIMARY_MODEL_KEY}' on '{source_file.name}' -> 6 stems", flush=True)
    run_model(source_file, PRIMARY_MODEL_KEY, output_dir)
    print(f"[stage 1/2] Done.", flush=True)

    drums_file = output_dir / f"{DRUM_SPLIT_SOURCE_STEM}.wav"
    if not drums_file.is_file():
        raise FileNotFoundError(
            f"Expected '{drums_file.name}' to be produced by '{PRIMARY_MODEL_KEY}' but it wasn't found."
        )

    print(f"[stage 2/2] Running '{DRUM_SPLIT_MODEL_KEY}' on '{drums_file.name}' -> "
          f"kick/snare/toms/hh/ride/crash", flush=True)
    run_model(drums_file, DRUM_SPLIT_MODEL_KEY, output_dir)
    print(f"[stage 2/2] Done.", flush=True)

    # Only leaves of the separation tree should remain: 'drums' was split
    # further into kick/snare/toms/hh/ride/crash, so it is no longer a leaf.
    drums_file.unlink()

    return sorted(output_dir.glob("*.wav"))


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("name", nargs="?", help="Source file name without extension (e.g. 'sample1'), or a full path to an audio file anywhere on disk")
    parser.add_argument("--model", help="Model key from Models/models.json, e.g. 'demucs_v4' or 'mdx23c'")
    parser.add_argument(
        "--full",
        action="store_true",
        help=f"Run the full pipeline ({PRIMARY_MODEL_KEY}, then split its "
             f"'{DRUM_SPLIT_SOURCE_STEM}' stem with {DRUM_SPLIT_MODEL_KEY}), "
             f"keeping only leaf stems in one folder",
    )
    parser.add_argument("--list-models", action="store_true", help="List available model keys and exit")
    args = parser.parse_args()

    if args.list_models:
        for key, model in load_models_manifest().items():
            print(f"{key}: {model['displayName']} (stems: {', '.join(model['stems'])})")
        return 0

    if not args.name:
        parser.error("<name> is required (or use --list-models)")

    if not args.full and not args.model:
        parser.error("--model is required unless --full is set")

    try:
        if args.full:
            output_files = separate_full_pipeline(args.name)
        else:
            output_files = separate_single_model(args.name, args.model)
    except (FileNotFoundError, ValueError) as e:
        print(f"Error: {e}", file=sys.stderr)
        return 1

    print("Wrote stems:")
    for f in output_files:
        print(f"  {f.name}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
