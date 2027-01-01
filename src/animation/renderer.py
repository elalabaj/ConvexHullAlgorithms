import json
import argparse
from pathlib import Path

import matplotlib.animation as animation
import matplotlib.pyplot as plt
import numpy as np
from matplotlib.collections import LineCollection


PROJECT_ROOT = Path(__file__).resolve().parents[2]


def read_points(path):
  with path.open("r", encoding="utf-8") as f:
    tokens = f.read().split()
  n = int(tokens[0])
  return [(float(tokens[2 * i + 1]), float(tokens[2 * i + 2])) for i in range(n)]


def read_steps(path):
  with path.open("r", encoding="utf-8") as f:
    steps_data = json.load(f)

  formatted_steps = []
  for step in steps_data:
    curr = [(pt["x"], pt["y"]) for pt in step["current_edges"]]
    hull = [(pt["x"], pt["y"]) for pt in step["hull_edges"]]
    mini = [[(pt["x"], pt["y"]) for pt in polygon]
            for polygon in step.get("mini_hulls", [])]
    formatted_steps.append(
        {"current_edges": curr, "hull_edges": hull, "mini_hulls": mini})
  return formatted_steps


def run_animation(points, steps, output_path):
  fig, ax = plt.subplots(figsize=(8, 8))

  # Convert points to numpy array for faster handling
  pts_arr = np.array(points)
  ax.scatter(pts_arr[:, 0], pts_arr[:, 1], color='blue')

  lines_mini = LineCollection([], colors='gray', linewidths=1, alpha=0.7)
  if any(step['mini_hulls'] for step in steps):
    lines_mini.set_label('Mini otoczki')
  ax.add_collection(lines_mini)

  (line_current,) = ax.plot([], [], color='orange', lw=2, label='Rozpatrywane')
  (line_hull,) = ax.plot([], [], color='green', lw=2, label='Otoczka')

  # Set axis limits with some padding so they don't jump around
  ax.set_xlim(np.min(pts_arr[:, 0]) - 1, np.max(pts_arr[:, 0]) + 1)
  ax.set_ylim(np.min(pts_arr[:, 1]) - 1, np.max(pts_arr[:, 1]) + 1)

  title = ax.set_title('')
  ax.legend(loc='upper right')

  def init():
    line_current.set_data([], [])
    line_hull.set_data([], [])
    lines_mini.set_segments([])
    title.set_text('')
    return lines_mini, line_current, line_hull, title

  def update(frame):
    state = steps[frame]
    lines_mini.set_segments(state['mini_hulls'])

    curr = state.get('current_edges', [])
    if curr:
      curr_arr = np.array(curr)
      line_current.set_data(curr_arr[:, 0], curr_arr[:, 1])
    else:
      line_current.set_data([], [])

    hull = state.get('hull_edges', [])
    if hull:
      hull_arr = np.array(hull)
      line_hull.set_data(hull_arr[:, 0], hull_arr[:, 1])
    else:
      line_hull.set_data([], [])

    title.set_text(f'Krok {frame + 1}/{len(steps)}')
    return lines_mini, line_current, line_hull, title

  # Decrease interval for faster playback (e.g., 50ms = 20 fps)
  ani = animation.FuncAnimation(
      fig,
      update,
      frames=len(steps),
      init_func=init,
      interval=50,
      blit=True,
      repeat=False,
  )

  # Save with a higher FPS (e.g., 10 or 15 instead of 2)
  print('Saving animation...')
  output_path.parent.mkdir(parents=True, exist_ok=True)
  ani.save(output_path, writer='pillow', fps=15)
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