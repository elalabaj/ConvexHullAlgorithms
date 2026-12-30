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
    curr = [(pt["x"], pt["y"]) for pt in step["current_edges"]]
    hull = [(pt["x"], pt["y"]) for pt in step["hull_edges"]]
    hulls = [
      [(pt["x"], pt["y"]) for pt in hull_data]
      for hull_data in step.get("hulls", [])
    ]
    highlighted = [
      [(pt["x"], pt["y"]) for pt in edge_data]
      for edge_data in step.get("highlighted_edges", [])
    ]
    formatted_steps.append({
      "current_edges": curr,
      "hull_edges": hull,
      "hulls": hulls,
      "highlighted_edges": highlighted,
    })
  return formatted_steps


def run_animation(points, steps, output_path):
  fig, ax = plt.subplots(figsize=(8, 8))

  # Convert points to numpy array for faster handling
  pts_arr = np.array(points)
  ax.scatter(pts_arr[:, 0], pts_arr[:, 1], color='blue')

  (line_current,) = ax.plot([], [], color='orange', lw=2, label='Rozpatrywane')
  (line_hull,) = ax.plot([], [], color='green', lw=2, label='Otoczka')
  hull_lines = []
  highlight_lines = []
  hull_colors = ['green', 'purple', 'cyan', 'gold', 'red', 'blue']

  # Set axis limits with some padding so they don't jump around
  ax.set_xlim(np.min(pts_arr[:, 0]) - 1, np.max(pts_arr[:, 0]) + 1)
  ax.set_ylim(np.min(pts_arr[:, 1]) - 1, np.max(pts_arr[:, 1]) + 1)

  title = ax.set_title('')

  def init():
    line_current.set_data([], [])
    line_hull.set_data([], [])
    title.set_text('')
    return line_current, line_hull, title

  def update(frame):
    state = steps[frame]

    for line in hull_lines:
      line.remove()
    hull_lines.clear()
    hulls = state.get('hulls', [])
    if hulls:
      line_hull.set_data([], [])
      for i, hull_data in enumerate(hulls):
        line, = ax.plot([], [], color=hull_colors[i % len(hull_colors)], lw=2)
        hull_lines.append(line)
        hull_arr = np.array(hull_data)
        line.set_data(hull_arr[:, 0], hull_arr[:, 1])
    else:
      hull = state.get('hull_edges', [])
      if hull:
        hull_arr = np.array(hull)
        line_hull.set_data(hull_arr[:, 0], hull_arr[:, 1])
      else:
        line_hull.set_data([], [])

    for line in highlight_lines:
      line.remove()
    highlight_lines.clear()
    highlighted = state.get('highlighted_edges', [])
    if highlighted:
      line_current.set_data([], [])
      for edge_data in highlighted:
        line, = ax.plot([], [], color='orange', lw=3)
        highlight_lines.append(line)
        edge_arr = np.array(edge_data)
        line.set_data(edge_arr[:, 0], edge_arr[:, 1])
    else:
      curr = state.get('current_edges', [])
      if curr:
        curr_arr = np.array(curr)
        line_current.set_data(curr_arr[:, 0], curr_arr[:, 1])
      else:
        line_current.set_data([], [])

    title.set_text(f'Krok {frame + 1}/{len(steps)}')
    return line_current, line_hull, title, *hull_lines, *highlight_lines

  # Decrease interval for faster playback (e.g., 50ms = 20 fps)
  ani = animation.FuncAnimation(
      fig,
      update,
      frames=len(steps),
      init_func=init,
      interval=50,
      blit=False,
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