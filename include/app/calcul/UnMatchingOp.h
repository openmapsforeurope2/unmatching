#ifndef _APP_CALCUL_UNMATCHINGOP_H_
#define _APP_CALCUL_UNMATCHINGOP_H_


//SOCLE
#include <ign/feature/sql/FeatureStorePostgis.h>

//EPG
#include <epg/log/EpgLogger.h>
#include <epg/log/ShapeLogger.h>
#include <ome2/calcul/utils/AttributeMerger.h>


namespace app{
namespace calcul{

	class UnMatchingOp {

	public:

	
        /// @brief 
        /// @param countryCode 
        /// @param verbose 
		UnMatchingOp(
            std::string countryCode,
            bool verbose
        );

        /// @brief 
        ~UnMatchingOp();


		/// \brief
		static void Compute(
			std::string countryCode, 
			bool verbose
		);


	private:
		//--
		ign::feature::sql::FeatureStorePostgis*                  _fsEdgeW;
		//--
		epg::log::EpgLogger*                                     _logger;
		//--
		epg::log::ShapeLogger*                                   _shapeLogger;
		//--
		std::string                                              _countryCode;
		//--
		ome2::calcul::utils::AttributeMerger*                    _attrMerger;
		//--
		bool                                                     _verbose;


	private:

		//--
		void _init();

		//--
		void _compute() ;
    };

}
}

#endif