#include <iostream>
#include <limits>
#include <string>
#include <vector>

using namespace std;

// Node representing a single song in a doubly linked list
class Song {
public:
  string title;
  string artist;
  Song *next;
  Song *prev;

  Song(const string &songTitle, const string &songArtist)
      : title(songTitle), artist(songArtist), next(nullptr), prev(nullptr) {}
};

// Class managing a playlist using a doubly linked list
class Playlist {
private:
  string name;
  Song *head;
  Song *tail;
  Song *current;

public:
  Playlist(const string &playlistName)
      : name(playlistName), head(nullptr), tail(nullptr), current(nullptr) {}

  // Destructor to free dynamically allocated Song nodes and avoid memory leaks
  ~Playlist() { clear(); }

  // Helper method to clear all nodes and release memory
  void clear() {
    Song *temp = head;
    while (temp != nullptr) {
      Song *nextNode = temp->next;
      delete temp;
      temp = nextNode;
    }
    head = tail = current = nullptr;
  }

  string getName() const { return name; }

  // Add a new song to the end of the playlist
  void addSong(const string &title, const string &artist) {
    Song *newSong = new Song(title, artist);
    if (tail == nullptr) {
      head = tail = current = newSong;
    } else {
      tail->next = newSong;
      newSong->prev = tail;
      tail = newSong;
    }
    cout << "Song \"" << title << "\" added successfully!" << endl;
  }

  // Delete a song by title and free memory
  bool deleteSong(const string &title) {
    Song *temp = head;
    while (temp != nullptr) {
      if (temp->title == title) {
        // Update pointers of surrounding nodes
        if (temp->prev != nullptr) {
          temp->prev->next = temp->next;
        } else {
          head = temp->next; // Deleting the head node
        }

        if (temp->next != nullptr) {
          temp->next->prev = temp->prev;
        } else {
          tail = temp->prev; // Deleting the tail node
        }

        // Update current song pointer if the currently playing song is deleted
        if (current == temp) {
          current = (temp->next != nullptr) ? temp->next : temp->prev;
        }

        delete temp; // Reclaims allocated memory
        cout << "Song \"" << title
             << "\" deleted successfully and memory freed." << endl;
        return true;
      }
      temp = temp->next;
    }
    cout << "Song \"" << title << "\" not found in playlist." << endl;
    return false;
  }

  // Display all songs in the playlist
  void viewPlaylist() const {
    cout << "\n===================================" << endl;
    cout << " Viewing Playlist: " << name << endl;
    cout << "===================================" << endl;
    if (head == nullptr) {
      cout << "(Playlist is empty)" << endl;
      cout << "-----------------------------------" << endl;
      return;
    }
    Song *temp = head;
    int index = 1;
    while (temp != nullptr) {
      cout << index << ". Title: " << temp->title
           << " | Artist: " << temp->artist;
      if (temp == current) {
        cout << "  <-- [Current Selection]";
      }
      cout << endl;
      temp = temp->next;
      index++;
    }
    cout << "-----------------------------------" << endl;
  }

  void PlayReversedPlaylist() {
    Song *temp = tail;

    while (temp != nullptr) {
      cout << "Song: " << temp->title << " | Artist: " << temp->artist << endl;
      temp = temp->prev;
    }
    cout << "\n";
  }

  // Play currently selected song
  void playCurrent() {
    if (current == nullptr) {
      cout << "No song currently selected or playlist is empty." << endl;
    } else {
      cout << "Currently Playing: " << current->title << " | "
           << current->artist << endl;
    }
  }

  // Advance to next song
  void playNext() {
    if (current == nullptr) {
      if (head != nullptr) {
        current = head;
        cout << "Now Playing: " << current->title << " | " << current->artist
             << endl;
      } else {
        cout << "Playlist is empty." << endl;
      }
      return;
    }
    if (current->next != nullptr) {
      current = current->next;
      cout << "Now Playing Next: " << current->title << " | " << current->artist
           << endl;
    } else {
      cout << "End of Playlist reached. Currently on: " << current->title
           << " | " << current->artist << endl;
    }
  }

  // Move to previous song
  void playPrevious() {
    if (current == nullptr) {
      if (tail != nullptr) {
        current = tail;
        cout << "Now Playing: " << current->title << " | " << current->artist
             << endl;
      } else {
        cout << "Playlist is empty." << endl;
      }
      return;
    }
    if (current->prev != nullptr) {
      current = current->prev;
      cout << "Now Playing Previous: " << current->title << " | "
           << current->artist << endl;
    } else {
      cout << "Start of Playlist reached. Currently on: " << current->title
           << " | " << current->artist << endl;
    }
  }
};

// Helper function to clear invalid cin states
void clearInput() {
  cin.clear();
  cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

int main() {
  vector<Playlist *> playlists;

  // Create a default initial playlist with sample songs
  Playlist *defaultPlaylist = new Playlist("Favorites");
  defaultPlaylist->addSong("Gods Plan", "Drake");
  defaultPlaylist->addSong("FWU", "Don Toliver");
  defaultPlaylist->addSong("24s", "J. Cole");
  playlists.push_back(defaultPlaylist);

  Playlist *activePlaylist = nullptr;

  while (true) {
    if (activePlaylist == nullptr) {
      // Main Menu: Playlist Selection & Management
      cout << "\n===================================" << endl;
      cout << "      MUSIC PLAYER - MAIN MENU     " << endl;
      cout << "===================================" << endl;
      cout << "1. View All Playlists" << endl;
      cout << "2. Create New Playlist" << endl;
      cout << "3. Select Active Playlist" << endl;
      cout << "4. Delete a Playlist" << endl;
      cout << "5. Exit" << endl;
      cout << "Enter choice: ";

      int choice;
      if (!(cin >> choice)) {
        clearInput();
        cout << "Invalid input. Please enter a number." << endl;
        continue;
      }

      switch (choice) {
      case 1: {
        cout << "\n--- Available Playlists ---" << endl;
        if (playlists.empty()) {
          cout << "No playlists available." << endl;
        } else {
          for (size_t i = 0; i < playlists.size(); ++i) {
            cout << i + 1 << ". " << playlists[i]->getName() << endl;
          }
        }
        break;
      }
      case 2: {
        clearInput();
        cout << "Enter new playlist name: ";
        string name;
        getline(cin, name);
        if (!name.empty()) {
          playlists.push_back(new Playlist(name));
          cout << "Playlist \"" << name << "\" created successfully!" << endl;
        } else {
          cout << "Playlist name cannot be empty." << endl;
        }
        break;
      }
      case 3: {
        if (playlists.empty()) {
          cout << "No playlists available to select." << endl;
          break;
        }
        cout << "\nSelect Playlist Number:" << endl;
        for (size_t i = 0; i < playlists.size(); ++i) {
          cout << i + 1 << ". " << playlists[i]->getName() << endl;
        }
        cout << "Enter index: ";
        int idx;
        if (cin >> idx && idx >= 1 &&
            idx <= static_cast<int>(playlists.size())) {
          activePlaylist = playlists[idx - 1];
          cout << "Switched to active playlist: \"" << activePlaylist->getName()
               << "\"" << endl;
        } else {
          clearInput();
          cout << "Invalid playlist index." << endl;
        }
        break;
      }
      case 4: {
        if (playlists.empty()) {
          cout << "No playlists available to delete." << endl;
          break;
        }
        cout << "\nSelect Playlist Number to Delete:" << endl;
        for (size_t i = 0; i < playlists.size(); ++i) {
          cout << i + 1 << ". " << playlists[i]->getName() << endl;
        }
        cout << "Enter index: ";
        int idx;
        if (cin >> idx && idx >= 1 &&
            idx <= static_cast<int>(playlists.size())) {
          Playlist *toDelete = playlists[idx - 1];
          string deletedName = toDelete->getName();
          delete toDelete; // Calls ~Playlist() which frees all Song nodes
          playlists.erase(playlists.begin() + (idx - 1));
          cout << "Playlist \"" << deletedName << "\" deleted and memory freed."
               << endl;
        } else {
          clearInput();
          cout << "Invalid playlist index." << endl;
        }
        break;
      }
      case 5: {
        // Clean up all allocated playlists before exiting
        for (Playlist *p : playlists) {
          delete p;
        }
        playlists.clear();
        cout << "Exiting Music Player. All memory freed. Goodbye!" << endl;
        return 0;
      }
      default:
        cout << "Invalid choice. Please select 1-5." << endl;
      }
    } else {
      // Active Playlist Menu
      cout << "\n===================================" << endl;
      cout << " PLAYLIST MENU [" << activePlaylist->getName() << "]" << endl;
      cout << "===================================" << endl;
      cout << "1. View Playlist Songs" << endl;
      cout << "2. Add Song" << endl;
      cout << "3. Delete Song" << endl;
      cout << "4. Play Currently Selected Song" << endl;
      cout << "5. Play Next Song" << endl;
      cout << "6. Play Previous Song" << endl;
      cout << "7. Return to Main Menu" << endl;
      cout << "Enter choice: ";

      int choice;
      if (!(cin >> choice)) {
        clearInput();
        cout << "Invalid input. Please enter a number." << endl;
        continue;
      }

      switch (choice) {
      case 1:
        activePlaylist->viewPlaylist();
        break;
      case 2: {
        clearInput();
        string title, artist;
        cout << "Enter Song Title: ";
        getline(cin, title);
        cout << "Enter Artist Name: ";
        getline(cin, artist);
        if (!title.empty()) {
          activePlaylist->addSong(title, artist);
        } else {
          cout << "Song title cannot be empty." << endl;
        }
        break;
      }
      case 3: {
        clearInput();
        string title;
        cout << "Enter Song Title to Delete: ";
        getline(cin, title);
        activePlaylist->deleteSong(title);
        break;
      }
      case 4:
        activePlaylist->playCurrent();
        break;
      case 5:
        activePlaylist->playNext();
        break;
      case 6:
        activePlaylist->playPrevious();
        break;
      case 7:
        cout << "Returning to Main Menu." << endl;
        activePlaylist = nullptr;
        break;
      default:
        cout << "Invalid choice. Please select 1-7." << endl;
      }
    }
  }

  return 0;
}