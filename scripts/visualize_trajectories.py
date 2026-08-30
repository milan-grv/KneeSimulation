import pandas as pd
import numpy as np
import matplotlib.pyplot as plt
import matplotlib.animation as animation
import matplotlib.cm as cm
import sys
import os

MAX_FORCE = 2000.0 #for tearing a ligament

class KneeVisualizer:
    def __init__(self, bones_csv_path, ligs_csv_path):
        """Initialisation and loading"""
        print("Loading data")
        self.df_bones = pd.read_csv(bones_csv_path)
        self.df_ligs = pd.read_csv(ligs_csv_path)
        
        self.bone_names = self.df_bones['bone_name'].unique()
        self.lig_names = self.df_ligs['ligament_name'].unique()
        
        self.bone_colors = ['#1f77b4', '#ff7f0e']
        
        self.cmap = plt.get_cmap('coolwarm')
        self.max_force = MAX_FORCE

    def _set_equal_aspect_3d(self, ax, X, Y, Z):
        max_range = np.array([X.max()-X.min(), Y.max()-Y.min(), Z.max()-Z.min()]).max() / 2.0
        mid_x = (X.max()+X.min()) * 0.5
        mid_y = (Y.max()+Y.min()) * 0.5
        mid_z = (Z.max()+Z.min()) * 0.5
        ax.set_xlim(mid_x - max_range, mid_x + max_range)
        ax.set_ylim(mid_y - max_range, mid_y + max_range)
        ax.set_zlim(mid_z - max_range, mid_z + max_range)
        ax.set_box_aspect([1, 1, 1])

    def animate_knee(self, skip_frames=10):
        fig = plt.figure(figsize=(10, 8))
        ax = fig.add_subplot(111, projection='3d')
        
        all_x = self.df_bones['pos_x'].values
        all_y = self.df_bones['pos_y'].values
        all_z = self.df_bones['pos_z'].values
        self._set_equal_aspect_3d(ax, all_x, all_y, all_z)
        
        ax.set_title('Biomechanical Animation with Ligament Heatmap', fontsize=14, fontweight='bold')
        ax.set_xlabel('X (m)')
        ax.set_ylabel('Y (m)')
        ax.set_zlabel('Z (m)')
        
        times = self.df_bones['time'].unique()
        animated_times = times[::skip_frames]
        
        lines_bones = {}
        points_bones = {}
        lines_ligs = {}
        
        #initialising bones
        for i, bone in enumerate(self.bone_names):
            c = self.bone_colors[i % len(self.bone_colors)]
            line, = ax.plot([], [], [], label=f'{bone} Path', color=c, alpha=0.3)
            point, = ax.plot([], [], [], marker='o', color=c, markersize=8)
            lines_bones[bone] = line
            points_bones[bone] = point

        #initialising ligaments
        for lig in self.lig_names:
            line, = ax.plot([], [], [], linewidth=3, label=f'Ligament: {lig}')
            lines_ligs[lig] = line
            
        ax.legend(loc='upper right', bbox_to_anchor=(1.2, 1))

        def update(frame_time):
            current_bones = self.df_bones[self.df_bones['time'] <= frame_time]
            current_ligs = self.df_ligs[self.df_ligs['time'] == frame_time]
            
            #updating bones
            for bone in self.bone_names:
                b_data = current_bones[current_bones['bone_name'] == bone]
                if not b_data.empty:
                    x, y, z = b_data['pos_x'].values, b_data['pos_y'].values, b_data['pos_z'].values
                    lines_bones[bone].set_data(x, y)
                    lines_bones[bone].set_3d_properties(z)
                    points_bones[bone].set_data([x[-1]], [y[-1]])
                    points_bones[bone].set_3d_properties([z[-1]])

            #updating ligaments
            for lig in self.lig_names:
                l_data = current_ligs[current_ligs['ligament_name'] == lig]
                if not l_data.empty:
                    p1x, p1y, p1z = l_data['p1_x'].values[0], l_data['p1_y'].values[0], l_data['p1_z'].values[0]
                    p2x, p2y, p2z = l_data['p2_x'].values[0], l_data['p2_y'].values[0], l_data['p2_z'].values[0]
                    force = l_data['force'].values[0]
                    
                    normalized_force = min(force / self.max_force, 1.0)
                    color = self.cmap(normalized_force)
                    
                    lines_ligs[lig].set_data([p1x, p2x], [p1y, p2y])
                    lines_ligs[lig].set_3d_properties([p1z, p2z])
                    lines_ligs[lig].set_color(color)
                    
            return list(lines_bones.values()) + list(points_bones.values()) + list(lines_ligs.values())

        print(f"Starting animation ({len(animated_times)} frames)...")
        ani = animation.FuncAnimation(fig, update, frames=animated_times, interval=30, blit=False)
        plt.show()

if __name__ == "__main__":
    bones_csv = sys.argv[1] if len(sys.argv) > 1 else "bones_results.csv"
    ligs_csv = sys.argv[2] if len(sys.argv) > 2 else "ligaments_results.csv"
    
    visualizer = KneeVisualizer(bones_csv, ligs_csv)
    visualizer.animate_knee(skip_frames=10)