#if defined(CATALYST_PLATFORM_LINUX)
//Header file.
#include <File/Core/File.h>

//Third party.
#include <portable-file-dialogs/portable-file-dialogs.h>

//STD.
#include <filesystem>
#include <fstream>

/*
*	File namespace, containing common code relating to files.
*/
namespace File
{

	/*
	*	Browses for a file.
	*	Returns if the action was successful.
	*/
	NO_DISCARD bool BrowseForFile(const bool save, DynamicString *const RESTRICT chosen_file, const char *const RESTRICT filter) NOEXCEPT
	{
		//Set up the filters.
		std::vector<std::string> filters;

		if (filter)
		{
			filters.emplace_back(filter);
		}
		
		else
		{
			filters.emplace_back("All Files");
			filters.emplace_back("*");
		}

		//Open different dialogs depending on whether this is to save or chose a file.
		if (save)
		{
			pfd::save_file save_file{ "Choose File", "", filters };

			const std::string result{ save_file.result() };

			if (result.empty())
			{
				return false;
			}

			else
			{
				*chosen_file = result.c_str();

				return true;
			}
		}
		
		else
		{
			pfd::open_file open_file{ "Choose File", "", filters };

			const std::vector<std::string> result{ open_file.result() };

			if (result.empty())
			{
				return false;
			}

			else
			{
				*chosen_file = result[0].c_str();

				return true;
			}
		}
	}

	/*
	*	Browses for a folder.
	*/
	NO_DISCARD bool BrowseForFolder(DynamicString *const RESTRICT chosen_folder) NOEXCEPT
	{
		pfd::select_folder select_folder{ "Choose Folder", "" };

		const std::string result{ select_folder.result() };

		if (result.empty())
		{
			return false;
		}

		else
		{
			*chosen_folder = result.c_str();

			return true;
		}
	}

	/*
	*	Creates a directory.
	*/
	void CreateDirectory(const char *const RESTRICT path) NOEXCEPT
	{
		std::filesystem::create_directories(path);
	}

	/*
	*	Creates a file.
	*/
	void CreateFile(const char *const RESTRICT path) NOEXCEPT
	{
		//A bit ugly, but open the file and close it.
		std::ofstream file{ path };
		file << "A file created with Linux. (:" << std::endl;
		file.close();
	}

	/*
	*	Returns if a file exists or not.
	*/
	NO_DISCARD bool Exists(const char *const RESTRICT file) NOEXCEPT
	{
		return std::filesystem::exists(file);
	}

	/*
	*	Deletes a file.
	*/
	void Delete(const char *const RESTRICT file) NOEXCEPT
	{
		std::filesystem::remove(file);
	}

	/*
	*	Returns the size of the file with the given file path.
	*/
	NO_DISCARD uint64 GetSize(const char *const RESTRICT file_path) NOEXCEPT
	{
		return std::filesystem::file_size(file_path);
	}

	/*
	*	Returns the last changed time for the given directory/file path.
	*	Expressed in seconds since epoch.
	*/
	NO_DISCARD uint64 LastChangedTime(const char *const RESTRICT directory_or_file_path) NOEXCEPT
	{
		const std::filesystem::file_time_type last_write_time{ std::filesystem::last_write_time(std::string(directory_or_file_path)) };
		const std::chrono::system_clock::duration time_since_epoch{ last_write_time.time_since_epoch() };

		return std::chrono::duration_cast<std::chrono::seconds>(time_since_epoch).count();
	}

}
#endif