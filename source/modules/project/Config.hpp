class Config
{
public:
	explicit Config();
	explicit Config(const char* config_path);
	~Config();

private:
	const char* m_folderPath = "C:/Development/cpp/PerfectAnnotation/config/project.json";
};