# C++ Doubly Linked List Music Player 🎵

A command-line music playlist manager built entirely from scratch in C++ to demonstrate the practical application of **Doubly Linked Lists** and dynamic memory management. 

Unlike standard arrays or vectors, this custom data structure allows for highly efficient $O(1)$ forward and backward navigation through the playlist, mimicking the core behavior of real-world media players like Spotify or Apple Music.

## 🚀 Features

* **$O(1)$ Bidirectional Traversal:** Seamlessly skip forward (`playNext`) and backward (`playPrevious`) through songs using `next` and `prev` pointers.
* **Dynamic Memory Management:** Safely allocates and deallocates memory on the heap. Includes a robust custom destructor (`~Playlist()`) that prevents memory leaks when playlists are deleted.
* **Multi-Playlist Support:** Create, switch between, and delete multiple playlists in a single session.
* **Edge Case Handling:** Safely handles operations on empty playlists, deleting the currently playing song, and reaching the `head` or `tail` bounds of the list.

## 🧠 The Data Structure

At the core of the application is the `Song` node and the `Playlist` manager:

* **`Song` (Node):** Contains the data (`title`, `artist`) and two pointers (`next` and `prev`).
* **`Playlist` (Linked List):** Maintains pointers to the `head` (start of the list), `tail` (end of the list for $O(1)$ insertions), and `current` (the currently playing track).

## 🛠️ Getting Started

### Prerequisites
* A C++ compiler (e.g., GCC, Clang, or MSVC) supporting C++11 or higher.

### Compilation & Execution
1. Clone the repository:
   ```bash
   git clone [https://github.com/yourusername/cpp-music-player.git](https://github.com/yourusername/cpp-music-player.git)
   cd cpp-music-player
