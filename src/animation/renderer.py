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
    if "hulls" in step:
      formatted_steps.append({
        "schema": "new",
        "hulls": [
          [(pt["x"], pt["y"]) for pt in hull_data]
          for hull_data in step.get("hulls", [])
        ],
        "highlighted_segments": [
          [(pt["x"], pt["y"]) for pt in segment]
          for segment in step.get("highlighted_segments", [])
        ],
        "hull_depths": step.get("hull_depths", []),
        "recursion_depth": step.get("recursion_depth", 0),
        "keep_depth_hulls": step.get("keep_depth_hulls", False),
      })
    else:
      formatted_steps.append({
        "schema": "legacy",
        "current_edges": [
          (pt["x"], pt["y"]) for pt in step.get("current_edges", [])
        ],
        "hull_edges": [
          (pt["x"], pt["y"]) for pt in step.get("hull_edges", [])
        ],
        "mini_hulls": [
          [(pt["x"], pt["y"]) for pt in polygon]
          for polygon in step.get("mini_hulls", [])
        ],
      })
  return formatted_steps


def run_animation(points, steps, output_path):
  fig, ax = plt.subplots(figsize=(8, 8))

  pts_arr = np.array(points)
  ax.scatter(pts_arr[:, 0], pts_arr[:, 1], color='blue')

  hull_lines = []
  highlight_lines = []
  persistent_hulls = {}

  lines_mini = LineCollection([], colors='gray', linewidths=1, alpha=0.7)
  if any(step["schema"] == "legacy" and step["mini_hulls"] for step in steps):
    lines_mini.set_label('Mini otoczki')
  ax.add_collection(lines_mini)
  (line_current,) = ax.plot([], [], color='orange', lw=2, label='Rozpatrywane')
  (line_hull,) = ax.plot([], [], color='green', lw=2, label='Otoczka')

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

    if state["schema"] == "legacy":
      for line in hull_lines:
        line.remove()
      hull_lines.clear()
      for line in highlight_lines:
        line.remove()
      highlight_lines.clear()
      persistent_hulls.clear()

      lines_mini.set_segments(state["mini_hulls"])
      curr = state["current_edges"]
      line_current.set_data(
        [p[0] for p in curr],
        [p[1] for p in curr]
      )
      hull = state["hull_edges"]
      line_hull.set_data(
        [p[0] for p in hull],
        [p[1] for p in hull]
      )
    else:
      line_current.set_data([], [])
      line_hull.set_data([], [])
      lines_mini.set_segments([])

      current_hulls = state["hulls"]
      current_depths = state["hull_depths"]
      if len(current_depths) != len(current_hulls):
        current_depths = [0] * len(current_hulls)
      keep_depth_hulls = state["keep_depth_hulls"]

      if keep_depth_hulls:
        for hull, depth in zip(current_hulls, current_depths):
          persistent_hulls.setdefault(depth, [])
          if hull not in persistent_hulls[depth]:
            persistent_hulls[depth].append(hull)
        recursion_depth = state["recursion_depth"]
        if state["highlighted_segments"]:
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
      for segment in state["highlighted_segments"]:
        line, = ax.plot([], [], color='orange', lw=3)
        highlight_lines.append(line)
        segment_arr = np.array(segment)
        line.set_data(segment_arr[:, 0], segment_arr[:, 1])

    title.set_text(f'Krok {frame + 1}/{len(steps)}')
    return lines_mini, line_current, line_hull, title, *hull_lines, *highlight_lines

  ani = animation.FuncAnimation(
      fig,
      update,
      frames=len(steps),
      init_func=init,
      interval=200,
      blit=False,
      repeat=False,
  )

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
