#if defined(CATALYST_PLATFORM_LINUX)
//Header file.
#include <Platform/File/BinaryInputFile.h>

//Core.
#include <Core/General/Print.h>
#include <Core/General/StaticString.h>

//Resources.
#if defined(CATALYST_HAS_EMBEDDED_RESOURCES)
	#include <Resources/EmbeddedResources.h>
#endif

//STD.
#include <fstream>

namespace Platform
{

	/*
	*	Binary input file implementation class definition.
	*/
	class BinaryInputFileImplementation final
	{

	public:

		//The file path.
		const char *RESTRICT _FilePath;

	#if defined(CATALYST_HAS_EMBEDDED_RESOURCES)
		//Denotes whether or not we have an embedded resource.
		bool _HasEmbeddedResource{ false };

		//The embedded resource.
		EmbeddedResource _EmbeddedResource;

		//The embedded resource cursor.
		uint64 _EmbeddedResourceCursor{ 0 };
	#endif

		//The underlying file stream.
		std::ifstream _FileStream;

		//The size.
		uint64 _Size;

	};

	static_assert(sizeof(BinaryInputFileImplementation) <= BinaryInputFile::ANY_SIZE, "Increase any size!");

	/*
	*	Constructor taking the file path.
	*/
	BinaryInputFile::BinaryInputFile(const char *const RESTRICT file_path) NOEXCEPT
	{
		//Cache the implementation.
		BinaryInputFileImplementation *const RESTRICT implementation{ _Implementation.Get<BinaryInputFileImplementation>() };

		//Construct the implementation.
		new (implementation) BinaryInputFileImplementation();

		//Set the file path.
		implementation->_FilePath = file_path;

	#if defined(CATALYST_HAS_EMBEDDED_RESOURCES)
		//First try and see if we can load an embedded resource.
		if (GetEmbeddedResource(file_path, &implementation->_EmbeddedResource))
		{
			implementation->_HasEmbeddedResource = true;
			implementation->_Size = implementation->_EmbeddedResource._Size;
		}

		//Otherwise, try to open the regular file stream.
		else
	#endif
		{
			//Open the file stream.
			implementation->_FileStream.open(file_path, std::ios::in | std::ios::binary);

			//Determine the size.
			if (implementation->_FileStream.is_open())
			{
				implementation->_FileStream.seekg(0, std::ios::end);
				implementation->_Size = implementation->_FileStream.tellg();
				implementation->_FileStream.clear();
				implementation->_FileStream.seekg(0, std::ios::beg);
			}
		}
	}

	/*
	*	Default destructor.
	*/
	BinaryInputFile::~BinaryInputFile() NOEXCEPT
	{
		//Cache the implementation.
		BinaryInputFileImplementation *const RESTRICT implementation{ _Implementation.Get<BinaryInputFileImplementation>() };

		//Close the file.
		if (implementation->_FileStream.is_open())
		{
			implementation->_FileStream.close();
		}

		//Call the destructor.
		implementation->~BinaryInputFileImplementation();
	}

	/*
	*	Bool operator overload.
	*/
	NO_DISCARD BinaryInputFile::operator bool() NOEXCEPT
	{
		//Cache the implementation.
		BinaryInputFileImplementation *const RESTRICT implementation{ _Implementation.Get<BinaryInputFileImplementation>() };

	#if defined(CATALYST_HAS_EMBEDDED_RESOURCES)
		if (implementation->_HasEmbeddedResource)
		{
			return true;
		}

		else
	#endif
		{
			return implementation->_FileStream.is_open();
		}
	}

	/*
	*	Returns the file path.
	*/
	RESTRICTED NO_DISCARD const char *const RESTRICT BinaryInputFile::GetFilePath() const NOEXCEPT
	{
		//Cache the implementation.
		const BinaryInputFileImplementation *const RESTRICT implementation{ _Implementation.Get<BinaryInputFileImplementation>() };

		return implementation->_FilePath;
	}

	/*
	*	Returns the size of this binary input file, in bytes.
	*/
	NO_DISCARD uint64 BinaryInputFile::Size() const NOEXCEPT
	{
		//Cache the implementation.
		const BinaryInputFileImplementation *const RESTRICT implementation{ _Implementation.Get<BinaryInputFileImplementation>() };

		return implementation->_Size;
	}

	/*
	*	Reads from this binary file.
	*/
	void BinaryInputFile::Read(void *const RESTRICT output, const uint64 size, const File::Endian endian) NOEXCEPT
	{
		//Cache the implementation.
		BinaryInputFileImplementation *const RESTRICT implementation{ _Implementation.Get<BinaryInputFileImplementation>() };

		//Read.
	#if defined(CATALYST_HAS_EMBEDDED_RESOURCES)
		if (implementation->_HasEmbeddedResource)
		{
			Memory::Copy(output, &implementation->_EmbeddedResource._Data[implementation->_EmbeddedResourceCursor], size);
			implementation->_EmbeddedResourceCursor += size;
		}
		
		else
	#endif
		{
			implementation->_FileStream.read(static_cast<char *const RESTRICT>(output), size);
		}

		//Flip endian, if needed.
		if (endian == File::Endian::BIG)
		{
			FlipEndian(output, size);
		}
	}

	/*
	*	Returns the current position, in bytes.
	*/
	NO_DISCARD uint64 BinaryInputFile::GetCurrentPosition() NOEXCEPT
	{
		//Cache the implementation.
		BinaryInputFileImplementation *const RESTRICT implementation{ _Implementation.Get<BinaryInputFileImplementation>() };

	#if defined(CATALYST_HAS_EMBEDDED_RESOURCES)
		if (implementation->_HasEmbeddedResource)
		{
			return implementation->_EmbeddedResourceCursor;
		}
		
		else
	#endif
		{
			return static_cast<uint64>(implementation->_FileStream.tellg());
		}
	}

	/*
	*	Sets the current position, in bytes.
	*/
	void BinaryInputFile::SetCurrentPosition(const uint64 position) NOEXCEPT
	{
		//Cache the implementation.
		BinaryInputFileImplementation *const RESTRICT implementation{ _Implementation.Get<BinaryInputFileImplementation>() };

	#if defined(CATALYST_HAS_EMBEDDED_RESOURCES)
		if (implementation->_HasEmbeddedResource)
		{
			implementation->_EmbeddedResourceCursor = position;
		}
		
		else
	#endif
		{
			implementation->_FileStream.seekg(position);
		}
	}

	/*
	*	Skips a number of bytes.
	*/
	void BinaryInputFile::Skip(const uint64 size) NOEXCEPT
	{
		SetCurrentPosition(GetCurrentPosition() + size);
	}

	/*
	*	Returns if this binary file has reached the end of file.
	*/
	NO_DISCARD bool BinaryInputFile::HasReachedEndOfFile() NOEXCEPT
	{
		return GetCurrentPosition() >= Size();
	}

	/*
	*	Returns if this binary input file is mapped.
	*/
	NO_DISCARD bool BinaryInputFile::IsMapped() const NOEXCEPT
	{
		//Cache the implementation.
		const BinaryInputFileImplementation *const RESTRICT implementation{ _Implementation.Get<BinaryInputFileImplementation>() };

	#if defined(CATALYST_HAS_EMBEDDED_RESOURCES)
		return implementation->_HasEmbeddedResource;
	#else
		return false;
	#endif
	}

	/*
	*	Returns the mapped data (assuming this binary input file is mapped).
	*/
	NO_DISCARD const void *const RESTRICT BinaryInputFile::GetMappedData() const NOEXCEPT
	{
		//Cache the implementation.
		const BinaryInputFileImplementation *const RESTRICT implementation{ _Implementation.Get<BinaryInputFileImplementation>() };

	#if defined(CATALYST_HAS_EMBEDDED_RESOURCES)
		return implementation->_EmbeddedResource._Data;
	#else
		return nullptr;
	#endif
	}

	/*
	*	Closes this binary file.
	*/
	void BinaryInputFile::Close() NOEXCEPT
	{
		//Cache the implementation.
		BinaryInputFileImplementation *const RESTRICT implementation{ _Implementation.Get<BinaryInputFileImplementation>() };

		//Unmap.
	#if defined(CATALYST_HAS_EMBEDDED_RESOURCES)
		if (!implementation->_HasEmbeddedResource)
	#endif
		{
			implementation->_FileStream.close();
		}
	}
	
}
#endif