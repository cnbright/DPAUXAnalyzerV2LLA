#ifndef DISPLAYPORTAUX_ANALYZER_RESULTS
#define DISPLAYPORTAUX_ANALYZER_RESULTS

#include <AnalyzerResults.h>

class DisplayPortAUXAnalyzer;
class DisplayPortAUXAnalyzerSettings;

class DisplayPortAUXAnalyzerResults : public AnalyzerResults
{
public:
	DisplayPortAUXAnalyzerResults( DisplayPortAUXAnalyzer* analyzer, DisplayPortAUXAnalyzerSettings* settings );
	virtual ~DisplayPortAUXAnalyzerResults();

	virtual void GenerateBubbleText( U64 frame_index, Channel& channel, DisplayBase display_base );
	virtual void GenerateExportFile( const char* file, DisplayBase display_base, U32 export_type_user_id );

	virtual void GenerateFrameTabularText(U64 frame_index, DisplayBase display_base );
	virtual void GeneratePacketTabularText( U64 packet_id, DisplayBase display_base );
	virtual void GenerateTransactionTabularText( U64 transaction_id, DisplayBase display_base );

	void AddFrameV2Sync( U64 starting_sample, U64 ending_sample, U64 sync_count, U64 detected_bitrate );
	void AddFrameV2Start( U64 starting_sample, U64 ending_sample, U64 packet_index );
	void AddFrameV2Data( U64 starting_sample, U64 ending_sample, U64 packet_index, U64 byte_index, U8 byte_value );
	void AddFrameV2Stop( U64 starting_sample, U64 ending_sample, U64 packet_index );

protected: //functions

protected:  //vars
	DisplayPortAUXAnalyzerSettings* mSettings;
	DisplayPortAUXAnalyzer* mAnalyzer;
};


#endif //DISPLAYPORTAUX_ANALYZER RESULTS
