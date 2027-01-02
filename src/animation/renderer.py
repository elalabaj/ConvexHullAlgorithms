import json
import argparse
from pathlib import Path

import matplotlib.animation as animation
import matplotlib.pyplot as plt
import numpy as np


PROJECT_ROOT = Path(__file__).resolve().parents[2]


def read_points(path):
  with path.open("r", encoding="utf-8") as f:
    n = int(f.readline())
    return [(float(f.readline()), float(f.readline())) for _ in range(n)]


def read_steps(path):
  with path.open("r", encoding="utf-8") as f:
    steps_data = json.load(f)

  formatted_steps = []
  for step in steps_data:
    hulls = [
      [(pt["x"], pt["y"]) for pt in hull_data]
      for hull_data in step.get("hulls", [])
    ]
    highlighted = [
      [(pt["x"], pt["y"]) for pt in edge_data]
      for edge_data in step.get("highlighted_segments", [])
    ]
    hull_depths = step.get("hull_depths", [0] * len(hulls))
    formatted_steps.append({
      "hulls": hulls,
      "highlighted_segments": highlighted,
      "hull_depths": hull_depths,
      "recursion_depth": step.get("recursion_depth", 0),
      "keep_depth_hulls": step.get("keep_depth_hulls", False),
    })
  return formatted_steps


def run_animation(points, steps, output_path):
  fig, ax = plt.subplots(figsize=(8, 8))

  # Convert points to numpy array for faster handling
  pts_arr = np.array(points)
  ax.scatter(pts_arr[:, 0], pts_arr[:, 1], color='blue')

  hull_lines = []
  highlight_lines = []
  persistent_hulls = {}

  # Set axis limits with some padding so they don't jump around
  ax.set_xlim(np.min(pts_arr[:, 0]) - 1, np.max(pts_arr[:, 0]) + 1)
  ax.set_ylim(np.min(pts_arr[:, 1]) - 1, np.max(pts_arr[:, 1]) + 1)

  title = ax.set_title('')

  def init():
    title.set_text('')
    return title,

  def update(frame):
    state = steps[frame]
    current_hulls = state.get('hulls', [])
    current_depths = state.get('hull_depths', [0] * len(current_hulls))
    keep_depth_hulls = state.get('keep_depth_hulls', False)

    if keep_depth_hulls:
      for hull, depth in zip(current_hulls, current_depths):
        persistent_hulls.setdefault(depth, [])
        if hull not in persistent_hulls[depth]:
          persistent_hulls[depth].append(hull)
      recursion_depth = state.get('recursion_depth', 0)
      if state.get('highlighted_segments', []):
        visible_hulls = current_hulls + persistent_hulls.get(recursion_depth, [])
      else:
        visible_hulls = persistent_hulls.get(recursion_depth, [])
    else:
      persistent_hulls.clear()
      visible_hulls = current_hulls

    for line in hull_lines:
      line.remove()
    hull_lines.clear()
    for hull_data in visible_hulls:
      line, = ax.plot([], [], color='green', lw=2)
      hull_lines.append(line)
      hull_arr = np.array(hull_data)
      line.set_data(hull_arr[:, 0], hull_arr[:, 1])

    for line in highlight_lines:
      line.remove()
    highlight_lines.clear()
    highlighted = state.get('highlighted_segments', [])
    for edge_data in highlighted:
      line, = ax.plot([], [], color='orange', lw=3)
      highlight_lines.append(line)
      edge_arr = np.array(edge_data)
      line.set_data(edge_arr[:, 0], edge_arr[:, 1])

    title.set_text(f'Krok {frame + 1}/{len(steps)}')
    return title, *hull_lines, *highlight_lines

  # Decrease interval for faster playback (e.g., 50ms = 20 fps)
  ani = animation.FuncAnimation(
      fig,
      update,
      frames=len(steps),
      init_func=init,
      interval=200,
      blit=False,
      repeat=False,
  )

  # Save with a higher FPS (e.g., 10 or 15 instead of 2)
  print('Saving animation...')
  output_path.parent.mkdir(parents=True, exist_ok=True)
  ani.save(output_path, writer='pillow', fps=5)
  print(f'Saved: {output_path}')

  plt.show()


def main():
  parser = argparse.ArgumentParser(description="Render a convex hull algorithm trace.")
  parser.add_argument("--points", type=Path, default=PROJECT_ROOT / "data/a.in")
  parser.add_argument("--steps", type=Path, default=PROJECT_ROOT / "output/traces/jarvis.json")
  parser.add_argument("--output", type=Path, default=PROJECT_ROOT / "output/gifs/jarvis.gif")
  args = parser.parse_args()

  points = read_points(args.points if args.points.is_absolute() else PROJECT_ROOT / args.points)
  steps = read_steps(args.steps if args.steps.is_absolute() else PROJECT_ROOT / args.steps)
  output = args.output if args.output.is_absolute() else PROJECT_ROOT / args.output
  run_animation(points, steps, output)


if __name__ == "__main__":
  main()